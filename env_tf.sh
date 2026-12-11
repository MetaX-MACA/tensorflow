# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

export MACA_PATH_SRC=/home/kanliu/tf_debug/maca_20231217-423
export MACA_PATH=/tmp/maca

export DEVINFO_ROOT=${MACA_PATH}
export MACA_CLANG_PATH=${MACA_PATH}/mxgpu_llvm
export WCUDA_PATH=${HOME}/wcuda # local wcuda path
export PATH=${MACA_PATH}/bin:${MACA_CLANG_PATH}/bin:${WCUDA_PATH}/bin:${WCUDA_PATH}/CUDA_DIR/bin:${PATH}

# TensorFlow
TF_LIB=${CONDA_PREFIX}/lib/python3.8/site-packages/tensorflow_core
export LD_LIBRARY_PATH=${TF_LIB}:${LD_LIBRARY_PATH}
# MACA LIB
export LD_LIBRARY_PATH=${MACA_PATH}/lib:${MACA_CLANG_PATH}/lib:${MACA_PATH}/ucx/lib:${MACA_PATH}/ompi/lib:${WCUDA_PATH}/CUDA_DIR/lib64:${LD_LIBRARY_PATH}
# Python path
#export PYTHONPATH=${HUGECTR_AND_DEPS} no need

export TF_CUDA_PATHS=${WCUDA_PATH}/CUDA_DIR
export TF_CUDA_COMPUTE_CAPABILITIES=7.0
export WCUDA_DEBUG=1

#PATH = /home/wye/wcuda/bin:/home/wye/mxc500_master_test/maca_versions/maca-current-tf/mxgpu_llvm/bin:/home/wye/mxc500_master_test/maca_versions/maca-current-tf/bin:/home/wye/mxc500_master_test/maca_versions/maca-current-tf/tools/wcuda/tools:/home/wye/mxc500_master_test/maca_versions/maca-current-tf/mxgpu_llvm/bin:/home/wye/mxc500_master_test/maca_versions/maca-current-tf/bin:/home/wye/mxc500_master_test/maca_versions/maca-current/mxgpu_llvm/bin:/home/wye/mxc500_master_test/maca_versions/maca-current/bin:/home/wye/local/miniconda3/envs/tf_1.15_maca/bin:/home/wye/local/miniconda3/condabin:/usr/local/cuda-11.7/bin:/home/wye/mxc500_master_test/maca_versions/maca-current/tools/wcuda/tools:/home/wye/mxc500_master_test/maca_versions/maca-current/mxgpu_llvm/bin:/home/wye/mxc500_master_test/maca_versions/maca-current/bin:/home/wye/project/git-repo:/home/wye/.devtools/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin
#"PATH": "/home/wye/wcuda/bin:/home/wye/maca/mxgpu_llvm/bin:/home/wye/maca/bin:/home/wye/maca/tools/wcuda/tools:/home/wye/maca/mxgpu_llvm/bin:/home/wye/maca/bin:/home/wye/miniconda3/envs/tensorflow/bin:/hom    e/wye/miniconda3/condabin:/home/wye/local/cuda-10.0/bin:/home/wye/.devtools/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin", "LD_LIBRARY_PATH": "/home/wye/maca/mxg    pu_llvm/lib:/home/wye/maca/lib:/home/wye/miniconda3/envs/tensorflow/lib/python3.8/site-packages/tensorflow_core:/home/wye/nvdia_tmp_deps/lib64:/home/wye/wcuda/CUDA_DIR/lib64"
