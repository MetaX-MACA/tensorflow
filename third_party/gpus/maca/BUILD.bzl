# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

cc_library(
        name = "maca-include",
        hdrs = glob(["**/*.h","**/*.hpp"]),
        visibility = ["//visibility:public"],
        includes = [
            "include",
            "include/mcc",
            "include/mcr",
            "include/mxc",
            "include/mcblas",
            "include/mcfft",
            "include/mcdnn",
            "include/mcsolver",
            "include/mcsparse",
            "include/mcrand",
            "include/common",
            "include/mctx",
            "include/mckl",
            "include/mcpti",
            "mxgpu_llvm/lib/clang/19/include/maca_std_wrappers/bits"
        ]
)

cc_library(
        name = "cub",
        hdrs = glob(["include/cub/**"]),
        visibility = ["//visibility:public"],
        includes = [
            "include/cub",
        ],
        deps = [":maca-include"]
)