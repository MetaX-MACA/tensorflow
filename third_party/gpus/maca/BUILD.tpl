# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

load("@bazel_skylib//:bzl_library.bzl", "bzl_library")

licenses(["restricted"])  # MPL2, portions GPL v3, LGPL v3, BSD-like

package(default_visibility = ["//visibility:public"])

config_setting(
    name = "using_mxcc",
    values = {
        "define": "using_maca_mxcc=true",
    },
)

cc_library(
    name = "maca_headers",
    hdrs = [
        "maca/maca_config.h",
        %{maca_headers}
    ],
    includes = [
        ".",
        "maca",
        "maca/include",
        "maca/include/mcrand",
        "maca/include/mcr",
        "maca/include/common",
        "maca/include/mctracer",
        "maca/include/flash_attn",
 #       "maca/lib/clang/12.0.0/include",
    ],
    visibility = ["//visibility:public"],
)

cc_library(
    name = "all_runtime",
   # copts = tsl_copts(),
    visibility = ["//visibility:public"],
    deps = [
        ":mcruntime",
        ":mccompiler",
        ":mcanalyzer",
        ":mxc-runtime64",
        ":mxkw",
        ":mxvpu",
    ],
    alwayslink = 1,
)

cc_library(
    name = "mccompiler",
    srcs = ["maca/lib/libmccompiler.so"],
    data = ["maca/lib/libmccompiler.so"],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mxkw",
    srcs = [
    "maca/lib/libmxkw.so",
    "maca/lib/libmxkw.so.1",
    "maca/lib/libmxkw.so.1.0.6",
    ],
    data = [
    "maca/lib/libmxkw.so",
    "maca/lib/libmxkw.so.1",
    "maca/lib/libmxkw.so.1.0.6",
    ],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mxvpu",
    srcs = ["maca/lib/libmxvpu.so"],
    data = ["maca/lib/libmxvpu.so"],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mcruntime",
    srcs = ["maca/lib/libmcruntime.so"],
    data = ["maca/lib/libmcruntime.so"],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mcanalyzer",
    srcs = [
    "maca/lib/libmcanalyzer.so",
    "maca/lib/libmcanalyzer.so.1.10",
    "maca/lib/libmcanalyzer.so.1.10.0",
    ],
    data = [
    "maca/lib/libmcanalyzer.so",
    "maca/lib/libmcanalyzer.so.1.10",
    "maca/lib/libmcanalyzer.so.1.10.0",
    ],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mxc-runtime64",
    srcs = [
    "maca/lib/libmxc-runtime64.so",
    "maca/lib/libmxc-runtime64.so.1",
    "maca/lib/libmxc-runtime64.so.1.3.0",
    ],
    data = [
    "maca/lib/libmxc-runtime64.so",
    "maca/lib/libmxc-runtime64.so.1",
    "maca/lib/libmxc-runtime64.so.1.3.0",
    ],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "%{mcfft}",
    srcs = ["maca/lib/%{mcfft_lib}"],
    data = ["maca/lib/%{mcfft_lib}"],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mcrand",
    srcs = ["maca/lib/%{mcrand_lib}"],
    data = ["maca/lib/%{mcrand_lib}"],
    includes = [
        ".",
        "maca/include",
        "maca/include/mcrand",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "miopen",
    srcs = ["maca/lib/%{miopen_lib}"],
    data = ["maca/lib/%{miopen_lib}"],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "mccl",
    srcs = ["maca/lib/%{mccl_lib}"],
    data = ["maca/lib/%{mccl_lib}"],
    includes = [
        ".",
        "maca/include",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

cc_library(
    name = "maca",
    visibility = ["//visibility:public"],
    deps = [
        ":maca_headers",
        ":mc",
        ":mcblas",
        ":%{mcfft}",
        ":mcrand",
        ":miopen",
        ":mcsparse",
        ":mctracer",
        ":mcsolver",
        ":mcFlashAttn"
    ],
)

bzl_library(
    name = "build_defs_bzl",
    srcs = ["build_defs.bzl"],
)

cc_library(
    name = "rocprim",
    srcs = [
#        "maca/include/mccub/mccub_version.hpp",
#        "maca/include/rocprim/rocprim_version.hpp",
    ],
    hdrs = glob([
#        "maca/include/mccub/**",
 #       "maca/include/rocprim/**",
    ]),
    includes = [
        ".",
  #      "maca/include/mccub",
   #     "maca/include/rocprim",
    ],
    visibility = ["//visibility:public"],
    deps = [
        "@local_config_maca//maca:maca_headers",
    ],
)

cc_library(
    name = "mcsparse",
    srcs = ["maca/lib/%{mcsparse_lib}"],
    data = ["maca/lib/%{mcsparse_lib}"],
)

cc_library(
    name = "mctracer",
    data = ["maca/lib/%{mctracer_lib}"],
)

cc_library(
    name = "mcsolver",
    srcs = ["maca/lib/%{mcsolver_lib}"],
    data = ["maca/lib/%{mcsolver_lib}"],
)

cc_library(
    name = "mcblas",
    srcs = ["maca/lib/%{mcblas_lib}"],
    data = ["maca/lib/%{mcblas_lib}"],
)

cc_library(
    name = "mcFlashAttn",
    srcs = ["maca/lib/%{libmcFlashAttn.so}"],
    data = ["maca/lib/%{libmcFlashAttn.so}"],
    includes = [
        ".",
        "maca/include",
        "maca/include/flash_attn",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
)

filegroup(
    name = "maca_root",
    srcs = [
        "maca/bin/clang-offload-bundler",
    ],
)

%{copy_rules}
