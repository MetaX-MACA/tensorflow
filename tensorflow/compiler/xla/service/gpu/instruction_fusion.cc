// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2017 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/

#include "tensorflow/compiler/xla/service/gpu/instruction_fusion.h"

#include <algorithm>
#include <vector>
#include <stack>

#include "absl/container/flat_hash_set.h"
#include "tensorflow/compiler/xla/hlo/ir/hlo_opcode.h"
#include "tensorflow/compiler/xla/service/fusion_node_indexing_evaluation.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_fusible.h"
#include "tensorflow/compiler/xla/service/gpu/ir_emission_utils.h"
#include "tensorflow/compiler/xla/xla_data.pb.h"

namespace xla {
namespace gpu {

namespace {
bool ElementIsF32OrF16(const Shape& shape) {
  PrimitiveType type = shape.element_type();
  return type == F32 || type == F16;
}
}  // namespace

/*static*/ bool GpuInstructionFusion::IsExpensive(
    const HloInstruction& instruction) {
  // Some floating-point math ops are cheap on the GPU.
  switch (instruction.opcode()) {
    case HloOpcode::kDivide:
    case HloOpcode::kSqrt:
    case HloOpcode::kRsqrt:
    case HloOpcode::kExp:
      if (ElementIsF32OrF16(instruction.shape())) {
        return false;
      }
      break;
    default:
      break;
  }
  return InstructionFusion::IsExpensive(instruction);
}

// Determine if the instruction's user-chain has large concat ops.
bool IsConcatOpTooLarge(const HloInstruction* instr) {
  absl::flat_hash_set<const HloInstruction*> visited;
  std::stack<const HloInstruction*> stack;
  absl::flat_hash_map<const HloInstruction*, absl::flat_hash_set<const HloInstruction*>> concat_to_unique_operand;
  stack.push(instr);

  while (!stack.empty()) {
    const HloInstruction* cur = stack.top();
    stack.pop();
    if (!visited.insert(cur).second) continue;

    if (cur->opcode() == HloOpcode::kConcatenate) {
      for (auto operand : cur->operands()){
        if (concat_to_unique_operand.contains(cur)) {
          concat_to_unique_operand[cur].insert(operand);
        } else {
          concat_to_unique_operand[cur] = {operand};
        }
      }
      // A concat op is considered too large if it has more than 41 unique operands.
      // The value 41 is a heuristic determined through simple experiments.
      if (concat_to_unique_operand[cur].size() >= 41){
        return true;
      }
    }

    for (const HloInstruction* op : cur->operands()){
      stack.push(op);
    }
  }

  // If the total count of unique operands across all concat ops exceeds 80,
  // the instruction is considered to have excessive concatenation.
  // The value 80 is a heuristic determined through simple experiments.
  int unique_operand_count = 0;
  for (const auto& [_, unique_operand_set] : concat_to_unique_operand) {
    unique_operand_count += unique_operand_set.size();
  }
  if (unique_operand_count >= 80){
    return true;
  }

  return false;
}

FusionDecision GpuInstructionFusion::ShouldFuseInexpensiveChecks(
    HloInstruction* consumer, int64_t operand_index) {
  HloInstruction* producer = consumer->mutable_operand(operand_index);

  // Output fusions are not currently supported on GPUs.
  if (producer->opcode() == HloOpcode::kFusion) {
    return "the producer is a fusion";
  }
  // Cost condition: not fuse (simple, expensive producers) and (consumers who
  // reuse operand elements).
  if (producer->opcode() != HloOpcode::kFusion && is_expensive(*producer) &&
      ReusesOperandElements(consumer, operand_index)) {
    return "the producer is expensive, and the consumer reuses inputs";
  }

  // For large Concat producers consumed by Reduce ops, fusion is prohibited.
  // Reason: To avoid introducing the multi-branch logic of Concat into EmitUnnestedReduction. 
  // The mxcc backend fails to optimize such complex branches effectively, causing register pressure to spike and spill into private memory.
  if (IsInputFusibleReduction(*consumer) && IsConcatOpTooLarge(producer)) {
    return "not fusing reduction fed by large concatenate";
  }

  // Do not fuse into fusions if the resulting kernel would suffer from
  // uncoalesced reads due to a transposed memory access pattern.
  if (IsInputFusibleReduction(*consumer) &&
      IsPhysicallyTransposing(*producer)) {
    return "fusing the producer would break read coalescing";
  }

  if (NoFusionPossible fusible =
          !IsProducerConsumerFusible(*producer, *consumer)) {
    return !fusible;
  }

  if (CreatesHeavyComputation(*producer, *consumer)) {
    return "the fusion would create a heavy computation";
  }

  if (NoFusionPossible fusible =
          !InstructionFusion::ShouldFuse(consumer, operand_index)) {
    return !fusible;
  }
  return {};
}

FusionDecision GpuInstructionFusion::ShouldFuse(HloInstruction* consumer,
                                                int64_t operand_index) {
  if (NoFusionPossible fusible =
          !ShouldFuseInexpensiveChecks(consumer, operand_index)) {
    return !fusible;
  }

  auto producer = consumer->operand(operand_index);
  const HloInstruction* transpose_op = nullptr;
  if (producer->opcode() == HloOpcode::kTranspose) {
    transpose_op = producer;
  } else if (consumer->opcode() == HloOpcode::kTranspose) {
    transpose_op = consumer;
  }

  if (transpose_op != nullptr) {
    const Shape& in_shape = transpose_op->operand(0)->shape();
    const Shape& out_shape = transpose_op->shape();
    if (in_shape.has_layout() && out_shape.has_layout() &&
        in_shape.dimensions_size() > 0 && out_shape.dimensions_size() > 0) {
      int64_t out_minor_dim_idx = out_shape.layout().minor_to_major(0);
      int64_t in_minor_dim_idx = in_shape.layout().minor_to_major(0);
      int64_t mapped_from_dim_idx = transpose_op->dimensions(out_minor_dim_idx);

      if (mapped_from_dim_idx != in_minor_dim_idx) {
        if (consumer->opcode() == HloOpcode::kConvolution || 
            consumer->opcode() == HloOpcode::kDot) {
            //skip
        } else {
            int64_t tensor_byte_size = ShapeUtil::ByteSizeOf(in_shape);
            const int64_t kDefusionThresholdBytes = 20 * 1024 * 1024; 
            if (tensor_byte_size > kDefusionThresholdBytes) {
                return "Defusion: Transpose strictly breaks innermost contiguous memory layout for large element-wise tensors";
            }
        }
      }
    }
  }

  // The following checks are potentially expensive.
  if (NoFusionPossible too_large =
          !FusionFitsInBudget(*consumer, *producer, device_info_,
                              /*is_consumer_producer_fusion=*/true)) {
    return !too_large;
  }

  if (consumer->opcode() != HloOpcode::kFusion) {
    return {};
  }

  // Also check that our emitter can handle the fusion node. We currently can
  // have exponential time/memory requirements for emitting certain fusion
  // kernels, in which case we don't want to fuse.
  // TODO(b/119692968): Remove this once we have fixed our fusion emitter.
  if (fusion_node_evaluations_.find(consumer) ==
      fusion_node_evaluations_.end()) {
    // We have no cached results for this fusion node yet. This can happen when
    // we run the InstructionFusion pass more than once. We can only cache the
    // results within one run.
    fusion_node_evaluations_.emplace(consumer,
                                     FusionNodeIndexingEvaluation(consumer));
  }
  if (fusion_node_evaluations_.at(consumer).CodeDuplicationTooHigh(producer)) {
    return "the fusion would result in an overly large code duplication";
  }
  return {};
}

HloInstruction::FusionKind GpuInstructionFusion::ChooseKind(
    const HloInstruction* producer, const HloInstruction* consumer) {
  return ChooseFusionKind(*producer, *consumer);
}

HloInstruction* GpuInstructionFusion::FuseInstruction(
    HloInstruction* fusion_instruction, HloInstruction* producer) {
  auto evaluation = fusion_node_evaluations_.find(fusion_instruction);
  if (evaluation == fusion_node_evaluations_.end()) {
    evaluation = fusion_node_evaluations_
                     .emplace(fusion_instruction,
                              FusionNodeIndexingEvaluation(fusion_instruction))
                     .first;
  }
  auto indexing_users = evaluation->second.RemoveFusionOperand(producer);
  HloInstruction* new_producer =
      InstructionFusion::FuseInstruction(fusion_instruction, producer);
  evaluation->second.UpdateEvaluationCache(new_producer, indexing_users);
  return new_producer;
}

}  // namespace gpu
}  // namespace xla
