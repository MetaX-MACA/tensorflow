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
            "include/flash_attn"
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

cc_library(
        name = "FlashAttn",
        data = ["lib/libmcFlashAttn.so"],
        hdrs = glob(["include/flash_attn/**"]),
        linkopts = [
        "-L ./lib/libmcFlashAttn.so",  # 定位.so文件所在目录
        "-lmcFlashAttn",  # 链接库（注意：若文件是libabc.so，此处写-labc）
        ],
        visibility = ["//visibility:public"],
        includes = [
            "include/flash_attn",
        ],
        deps = [":maca-include"]
)
