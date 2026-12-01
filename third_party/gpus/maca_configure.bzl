# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

"""Repository rule for maca autoconfiguration.

`maca_configure` depends on the following environment variables:

  * `TF_NEED_MX`: Whether to enable building with mxcc.
  * `GCC_HOST_COMPILER_PATH`: The GCC host compiler path
  * `MACA_PATH`: The path to the maca toolkit. Default is `/opt/maca`.
  * `TF_MACA_METAXGPU_TARGETS`: The METAXGPU targets.
"""

load(
    "//third_party/remote_config:common.bzl",
    "config_repo_label",
    "err_out",
    "execute",
    "files_exist",
    "get_bash_bin",
    "get_cpu_value",
    "get_host_environ",
    "get_python_bin",
    "raw_exec",
    "realpath",
    "which",
)

load(
    ":cuda_configure.bzl",
    "enable_cuda",
    "make_copy_dir_rule",
  #  "make_copy_dir_rule_with_maca",
    "make_copy_files_rule",
    "to_list_of_strings",
)

_GCC_HOST_COMPILER_PATH = "GCC_HOST_COMPILER_PATH"
_GCC_HOST_COMPILER_PREFIX = "GCC_HOST_COMPILER_PREFIX"
_MACA_TOOLKIT_PATH = "MACA_PATH"
_TF_MACA_METAXGPU_TARGETS = "TF_MACA_METAXGPU_TARGETS"
_TF_MACA_CONFIG_REPO = "TF_MACA_CONFIG_REPO"

_DEFAULT_MACA_TOOLKIT_PATH = "/opt/maca"

def verify_build_defines(params):
    """Verify all variables that crosstool/BUILD.maca.tpl expects are substituted.

    Args:
      params: dict of variables that will be passed to the BUILD.tpl template.
    """
    missing = []
    for param in [
        "cxx_builtin_include_directories",
        "extra_no_canonical_prefixes_flags",
        "host_compiler_path",
        "host_compiler_prefix",
        "linker_bin_path",
        "unfiltered_compile_flags",
    ]:
        if ("%{" + param + "}") not in params:
            missing.append(param)

    if missing:
        auto_configure_fail(
            "BUILD.maca.tpl template is missing these variables: " +
            str(missing) +
            ".\nWe only got: " +
            str(params) +
            ".",
        )

def find_cc(repository_ctx):
    """Find the C++ compiler."""

    # Return a dummy value for GCC detection here to avoid error
    target_cc_name = "gcc"
    cc_path_envvar = _GCC_HOST_COMPILER_PATH
    cc_name = target_cc_name

    cc_name_from_env = get_host_environ(repository_ctx, cc_path_envvar)
    if cc_name_from_env:
        cc_name = cc_name_from_env
    if cc_name.startswith("/"):
        # Absolute path, maybe we should make this supported by our which function.
        return cc_name
    cc = which(repository_ctx, cc_name)
    if cc == None:
        fail(("Cannot find {}, either correct your path or set the {}" +
              " environment variable").format(target_cc_name, cc_path_envvar))
    return cc

_INC_DIR_MARKER_BEGIN = "#include <...>"

def _cxx_inc_convert(path):
    """Convert path returned by cc -E xc++ in a complete path."""
    path = path.strip()
    return path

def _get_cxx_inc_directories_impl(repository_ctx, cc, lang_is_cpp):
    """Compute the list of default C or C++ include directories."""
    if lang_is_cpp:
        lang = "c++"
    else:
        lang = "c"

    # TODO: We pass -no-canonical-prefixes here to match the compiler flags,
    #       but in maca_clang CROSSTOOL file that is a `feature` and we should
    #       handle the case when it's disabled and no flag is passed
    result = raw_exec(repository_ctx, [
        cc,
        "-no-canonical-prefixes",
        "-E",
        "-x" + lang,
        "-",
        "-v",
    ])
    stderr = err_out(result)
    index1 = stderr.find(_INC_DIR_MARKER_BEGIN)
    if index1 == -1:
        return []
    index1 = stderr.find("\n", index1)
    if index1 == -1:
        return []
    index2 = stderr.rfind("\n ")
    if index2 == -1 or index2 < index1:
        return []
    index2 = stderr.find("\n", index2 + 1)
    if index2 == -1:
        inc_dirs = stderr[index1 + 1:]
    else:
        inc_dirs = stderr[index1 + 1:index2].strip()

    return [
        str(repository_ctx.path(_cxx_inc_convert(p)))
        for p in inc_dirs.split("\n")
    ]

def get_cxx_inc_directories(repository_ctx, cc):
    """Compute the list of default C and C++ include directories."""

    # For some reason `clang -xc` sometimes returns include paths that are
    # different from the ones from `clang -xc++`. (Symlink and a dir)
    # So we run the compiler with both `-xc` and `-xc++` and merge resulting lists
    includes_cpp = _get_cxx_inc_directories_impl(repository_ctx, cc, True)
    includes_c = _get_cxx_inc_directories_impl(repository_ctx, cc, False)

    includes_cpp_set = depset(includes_cpp)
    return includes_cpp + [
        inc
        for inc in includes_c
        if inc not in includes_cpp_set.to_list()
    ]

def auto_configure_fail(msg):
    """Output failure message when maca configuration fails."""
    red = "\033[0;31m"
    no_color = "\033[0m"
    fail("\n%smaca Configuration Error:%s %s\n" % (red, no_color, msg))

def auto_configure_warning(msg):
    """Output warning message during auto configuration."""
    yellow = "\033[1;33m"
    no_color = "\033[0m"
    print("\n%sAuto-Configuration Warning:%s %s\n" % (yellow, no_color, msg))

# END cc_configure common functions (see TODO above).

def _maca_include_path(repository_ctx, maca_config, bash_bin):
    """Generates the cxx_builtin_include_directory entries for maca inc dirs.

    Args:
      repository_ctx: The repository context.
      maca_config: The path to the gcc host compiler.

    Returns:
      A string containing the Starlark string for each of the gcc
      host compiler include directories, which can be added to the CROSSTOOL
      file.
    """
    inc_dirs = []

    # Add MACA headers (needs to match $MACA_PATH)
    inc_dirs.append(maca_config.maca_toolkit_path + "/include")

    # Add MACA-Clang headers (realpath relative to compiler binary)
    maca_toolkit_path = realpath(repository_ctx, maca_config.maca_toolkit_path, bash_bin)
    inc_dirs.append(maca_toolkit_path + "/include/common")
    inc_dirs.append(maca_toolkit_path + "/include/mcblas")
    inc_dirs.append(maca_toolkit_path + "/include/mckl")
    inc_dirs.append(maca_toolkit_path + "/include/mcr")
    inc_dirs.append(maca_toolkit_path + "/include/mcdnn")
    inc_dirs.append(maca_toolkit_path + "/include/mcfft")
    inc_dirs.append(maca_toolkit_path + "/include/mcc")
    inc_dirs.append(maca_toolkit_path + "/include/mcrand")
    inc_dirs.append(maca_toolkit_path + "/include/mctrace")
    inc_dirs.append(maca_toolkit_path + "/mxgpu_llvm/lib/clang/19/include")

    return inc_dirs

def _enable_maca(repository_ctx):
    enable_maca = get_host_environ(repository_ctx, "TF_NEED_MACA")
    if enable_maca == "1":
        if get_cpu_value(repository_ctx) != "Linux":
            auto_configure_warning("maca configure is only supported on Linux")
            return False
        return True
    return False

def _metaxgpu_targets(repository_ctx, maca_toolkit_path, bash_bin):
    """Returns a list of strings representing METAXGPU targets."""
    return ["xcore1000"]

def _mxcc_env(repository_ctx):
    """Returns the environment variable string for mxcc.

    Args:
        repository_ctx: The repository context.

    Returns:
        A string containing environment variables for mxcc.
    """
    mxcc_env = ""
    for name in [
        "MACA_CLANG_PATH",
        "DEVICE_LIB_PATH",
        "MACA_VDI_HOME",
        "MXCC_VERBOSE",
        "MXCC_COMPILE_FLAGS_APPEND",
        "MXCC_LINK_FLAGS_APPEND",
    ]:
        env_value = get_host_environ(repository_ctx, name)
        if env_value:
            mxcc_env = (mxcc_env + " " + name + "=\"" + env_value + "\";")
    return mxcc_env.strip()

def _crosstool_verbose(repository_ctx):
    """Returns the environment variable value CROSSTOOL_VERBOSE.

    Args:
        repository_ctx: The repository context.

    Returns:
        A string containing value of environment variable CROSSTOOL_VERBOSE.
    """
    return get_host_environ(repository_ctx, "CROSSTOOL_VERBOSE", "0")

def _lib_name(lib, version = "", static = False):
    """Constructs the name of a library on Linux.

    Args:
      lib: The name of the library, such as "maca"
      version: The version of the library.
      static: True the library is static or False if it is a shared object.

    Returns:
      The platform-specific name of the library.
    """
    if static:
        return "lib%s.a" % lib
    else:
        if version:
            version = ".%s" % version
        return "lib%s.so%s" % (lib, version)

def _maca_lib_paths(repository_ctx, lib, basedir, version):
    file_name = _lib_name(lib, version, static = False)
    return [
        repository_ctx.path("%s/lib/%s" % (basedir, file_name)),
    ]

def _batch_files_exist(repository_ctx, libs_paths, bash_bin):
    all_paths = []
    for row in libs_paths:
        lib_paths = row[1]
        for lib_path in lib_paths:
            all_paths.append(lib_path)
    return files_exist(repository_ctx, all_paths, bash_bin)

def _select_maca_lib_paths(repository_ctx, libs_paths, bash_bin):
    test_results = _batch_files_exist(repository_ctx, libs_paths, bash_bin)

    libs = {}
    i = 0
    for row in libs_paths:
        name = row[0]
        lib_paths = row[1]
        optional = (len(row) > 2 and row[2] == True)
        selected_path = None
        for path in lib_paths:
            if test_results[i] and selected_path == None:
                # For each lib select the first path that exists.
                selected_path = path
            i = i + 1
        if selected_path == None:
            if optional:
                libs[name] = None
                continue
            else:
                auto_configure_fail("Cannot find maca library %s" % name)

        libs[name] = struct(file_name = selected_path.basename, path = realpath(repository_ctx, selected_path, bash_bin))

    return libs

def _find_libs(repository_ctx, maca_config, rccl_path, bash_bin):
    """Returns the maca libraries on the system.

    Args:
      repository_ctx: The repository context.
      maca_config: The maca config as returned by _get_maca_config
      bash_bin: the path to the bash interpreter

    Returns:
      Map of library names to structs of filename and path
    """
    libs_paths = [
        (name + name_ext, _maca_lib_paths(repository_ctx, name, path, version))
        for name, name_ext, path, version in [
            ("mccompiler", "", maca_config.maca_toolkit_path, ""),
            ("mcruntime", "", maca_config.maca_toolkit_path, ""),
            ("mccl", "", maca_config.maca_toolkit_path, ""),
            ("mxkw", "", maca_config.maca_toolkit_path, ""),
            ("mxkw", "_1", maca_config.maca_toolkit_path, "1"),
            ("mxkw", "_1_0_6", maca_config.maca_toolkit_path, "1.0.6"),
            ("mxvpu", "", maca_config.maca_toolkit_path, ""),
            ("mcanalyzer", "", maca_config.maca_toolkit_path, ""),
            ("mcanalyzer", "_1_10", maca_config.maca_toolkit_path, "1.10"),
            ("mcanalyzer", "_1_10_0", maca_config.maca_toolkit_path, "1.10.0"),
            ("mxc-runtime64", "", maca_config.maca_toolkit_path, ""),
            ("mxc-runtime64", "_1", maca_config.maca_toolkit_path, "1"),
            ("mxc-runtime64", "_1_3_0", maca_config.maca_toolkit_path, "1.3.0"),
            # ("mcblas", "", maca_config.maca_toolkit_path, ""),
            # ("mcfft", "", maca_config.maca_toolkit_path, ""),
            # ("mcrand", "", maca_config.maca_toolkit_path, ""),
            # ("mcsparse", "", maca_config.maca_toolkit_path, ""),
            # ("mcsolver", "", maca_config.maca_toolkit_path, ""),
        ]
    ]

    return _select_maca_lib_paths(repository_ctx, libs_paths, bash_bin)

def find_maca_config(repository_ctx):
    """Returns maca config dictionary from running find_maca_config.py"""
    
    python_bin = get_python_bin(repository_ctx)
    exec_result = execute(repository_ctx, [python_bin, repository_ctx.attr._find_maca_config])
    if exec_result.return_code:
        auto_configure_fail("Failed to run find_maca_config.py: %s" % err_out(exec_result))

    # Parse the dict from stdout.
    return dict([tuple(x.split(": ")) for x in exec_result.stdout.splitlines()])

def _get_maca_config(repository_ctx, bash_bin):
    """Detects and returns information about the maca installation on the system.

    Args:
      repository_ctx: The repository context.
      bash_bin: the path to the path interpreter

    Returns:
      A struct containing the following fields:
        maca_toolkit_path: The maca toolkit installation directory.
        metaxgpu_targets: A list of the system's METAXGPU targets.
        maca_version_number: The version of maca on the system.
        mcruntime_version_number: The version of MACA Runtime on the system.
    """
    config = find_maca_config(repository_ctx)
    maca_toolkit_path = config["maca_toolkit_path"]
    execroot_path = config["execroot_path"]
    maca_version_number = config["maca_version_number"]
    mcruntime_version_number = config["mcruntime_version_number"]
    return struct(
        metaxgpu_targets = _metaxgpu_targets(repository_ctx, maca_toolkit_path, bash_bin),
        maca_toolkit_path = maca_toolkit_path,
        execroot_path = execroot_path,
        maca_version_number = maca_version_number,
        mcruntime_version_number = mcruntime_version_number,
    )

def _tpl_path(repository_ctx, labelname):
    return repository_ctx.path(Label("//third_party/gpus/%s.tpl" % labelname))

def _tpl(repository_ctx, tpl, substitutions = {}, out = None):
    if not out:
        out = tpl.replace(":", "/")
    repository_ctx.template(
        out,
        _tpl_path(repository_ctx, tpl),
        substitutions,
    )

_DUMMY_CROSSTOOL_BZL_FILE = """
def error_gpu_disabled():
  fail("ERROR: Building with --config=maca but TensorFlow is not configured " +
       "to build with GPU support. Please re-run ./configure and enter 'Y' " +
       "at the prompt to build with GPU support.")

  native.genrule(
      name = "error_gen_crosstool",
      outs = ["CROSSTOOL"],
      cmd = "echo 'Should not be run.' && exit 1",
  )

  native.filegroup(
      name = "crosstool",
      srcs = [":CROSSTOOL"],
      output_licenses = ["unencumbered"],
  )
"""

_DUMMY_CROSSTOOL_BUILD_FILE = """
load("//crosstool:error_gpu_disabled.bzl", "error_gpu_disabled")

error_gpu_disabled()
"""

def _create_dummy_repository(repository_ctx):
    # Set up BUILD file for maca/.
    _tpl(
        repository_ctx,
        "maca:build_defs.bzl",
        {
            "%{maca_is_configured}": "False",
            "%{gpu_is_configured}": "if_true" if enable_cuda(repository_ctx) else "if_false",
            "%{maca_extra_copts}": "[]",
            "%{maca_gpu_architectures}": "[]",
            "%{maca_version_number}": "0",
        },
    )
    _tpl(
        repository_ctx,
        "maca:BUILD",
        {
            "%{mxcc_lib}": _lib_name("mcruntime"),
            "%{mccompiler_lib}": _lib_name("mccompiler"),
            # "%{mcblas_lib}": _lib_name("mcblas"),
            "%{mccl_lib}": _lib_name("mccl"),
            # "%{mcfft_lib}": _lib_name("mcfft"),
            # "%{mcrand_lib}": _lib_name("mcrand"),
            # "%{mcsparse_lib}": _lib_name("mcsparse"),
            # "%{mctracer_lib}": _lib_name("mctracer"),
            # "%{mcsolver_lib}": _lib_name("mcsolver"),
            "%{copy_rules}": "",
            "%{maca_headers}": "",
        },
    )

    # Create dummy files for the maca toolkit since they are still required by
    # tensorflow/compiler/xla/stream_executor/maca:maca_rpath
   # repository_ctx.file("/opt/maca/include/mcr/mc_runtime.h", "")

    # Set up maca_config.h, which is used by
    # tensorflow/compiler/xla/stream_executor/dso_loader.cc.
    _tpl(
        repository_ctx,
        "maca:maca_config.h",
        {
            "%{maca_toolkit_path}": _DEFAULT_MACA_TOOLKIT_PATH,
        },
        "maca/maca/maca_config.h",
    )

    # If maca_configure is not configured to build with GPU support, and the user
    # attempts to build with --config=maca, add a dummy build rule to intercept
    # this and fail with an actionable error message.
    repository_ctx.file(
        "crosstool/error_gpu_disabled.bzl",
        _DUMMY_CROSSTOOL_BZL_FILE,
    )
    repository_ctx.file("crosstool/BUILD", _DUMMY_CROSSTOOL_BUILD_FILE)

def _norm_path(path):
    """Returns a path with '/' and remove the trailing slash."""
    path = path.replace("\\", "/")
    if path[-1] == "/":
        path = path[:-1]
    return path

def _genrule(src_dir, genrule_name, command, outs):
    """Returns a string with a genrule.

    Genrule executes the given command and produces the given outputs.
    """
    return (
        "genrule(\n" +
        '    name = "' +
        genrule_name + '",\n' +
        "    outs = [\n" +
        outs +
        "\n    ],\n" +
        '    cmd = """\n' +
        command +
        '\n   """,\n' +
        ")\n"
    )

def _compute_maca_extra_copts(repository_ctx, metaxgpu_targets):
    metaxgpu_target_flags = ["--offload-arch=" +
                           metaxgpu_target for metaxgpu_target in metaxgpu_targets]
    return str(metaxgpu_target_flags)

def _create_local_maca_repository(repository_ctx):
    """Creates the repository containing files set up to build with maca."""

    tpl_paths = {labelname: _tpl_path(repository_ctx, labelname) for labelname in [
        "maca:build_defs.bzl",
        "maca:BUILD",
        "crosstool:BUILD.maca",
        "crosstool:mxcc_cc_toolchain_config.bzl",
        "crosstool:clang/bin/crosstool_wrapper_driver_maca",
        "maca:maca_config.h",
    ]}

    bash_bin = get_bash_bin(repository_ctx)
    maca_config = _get_maca_config(repository_ctx, bash_bin)

    # copy maca to execroot
    # The compiler implicitly adds some header references, which has 
    # permission issues and requires copying maca to the relevant path
    maca_path = maca_config.maca_toolkit_path
     
    maca_out_path = maca_config.execroot_path + "/maca"

    maca_toolkit_path = maca_config.maca_toolkit_path
    #maca_toolkit_path = maca_out_path

    # For maca 4.1 and above use mcfft, older maca versions use rocfft
    maca_version_number = int(maca_config.maca_version_number)

    # For maca 5.2 and above, find MIOpen and RCCL in the main maca lib path
    mccl_path = maca_toolkit_path + "/lib" 
    
    # Copy header and library files to execroot.
    
    copy_rules = [
        make_copy_dir_rule(
            repository_ctx,
            name = "maca-include",
            src_dir = maca_toolkit_path + "/include",
            out_dir = "maca/include",
        ),
    ]

    metaxgpu_include_path = maca_toolkit_path + "/mxgpu_llvm/lib"
    copy_rules.append(
        make_copy_dir_rule(
            repository_ctx,
            name = "metaxgpu-include",
            src_dir = metaxgpu_include_path,
            out_dir = "maca/lib",
        ),
    )
    # explicitly copy (into the local_config_maca repo) the $maca_PATH/include/mcinclude and
    # $maca_PATH/rocrand/include dirs, only once the softlink to them in $maca_PATH/include
    # dir has been removed. This removal will happen in a near-future maca release.
    mcrand_include = ""
    mcrand_include_softlink = maca_toolkit_path + "/include/mcrand"
    softlink_exists = files_exist(repository_ctx, [mcrand_include_softlink], bash_bin)
    if not softlink_exists[0]:
        mcrand_include = '":mcrand-include",\n'
        copy_rules.append(
            make_copy_dir_rule(
                repository_ctx,
                name = "mcrand-include",
                src_dir = maca_toolkit_path + "/include/mcrand",
                out_dir = "maca/include/mcrand",
            ),
        )

    maca_libs = _find_libs(repository_ctx, maca_config, mccl_path, bash_bin)
    
    maca_lib_srcs = []
    maca_lib_outs = []
    for lib in maca_libs.values():
        if lib:
            maca_lib_srcs.append(lib.path)
            maca_lib_outs.append("maca/lib/" + lib.file_name)
    copy_rules.append(make_copy_files_rule(
        repository_ctx,
        name = "maca-lib",
        srcs = maca_lib_srcs,
        outs = maca_lib_outs,
    ))

    clang_offload_bundler_path = maca_toolkit_path + "/llvm/bin/clang-offload-bundler"

    # copy files mentioned in third_party/gpus/maca/BUILD
    copy_rules.append(make_copy_files_rule(
        repository_ctx,
        name = "maca-bin",
        srcs = [
            clang_offload_bundler_path,
        ],
        outs = [
            "maca/bin/" + "clang-offload-bundler",
        ],
    ))

    # Set up BUILD file for maca/
    repository_ctx.template(
        "maca/build_defs.bzl",
        tpl_paths["maca:build_defs.bzl"],
        {
            "%{maca_is_configured}": "True",
            "%{gpu_is_configured}": "if_true",
            "%{maca_extra_copts}": _compute_maca_extra_copts(
                repository_ctx,
                maca_config.metaxgpu_targets,
            ),
            "%{maca_gpu_architectures}": str(maca_config.metaxgpu_targets),
            "%{maca_version_number}": str(maca_version_number),
        },
    )

    repository_dict = {
        "%{mc_lib}": maca_libs["mcruntime"].file_name,
        "%{mccompiler_lib}": maca_libs["mccompiler"].file_name,
        "%{mxkw_lib}": maca_libs["mxkw"].file_name,
        "%{mxkw_1_lib}": maca_libs["mxkw_1"].file_name,
        "%{mxkw_1_0_6_lib}": maca_libs["mxkw_1_0_6"].file_name,
        "%{mcanalyzer_lib}": maca_libs["mcanalyzer"].file_name,
        "%{mcanalyzer_1_10_lib}": maca_libs["mcanalyzer_1_10"].file_name,
        "%{mcanalyzer_1_10_0_lib}": maca_libs["mcanalyzer_1_10_0"].file_name,
        "%{mxc-runtime64_lib}": maca_libs["mxc-runtime64"].file_name,
        "%{mxc-runtime64_1_lib}": maca_libs["mxc-runtime64_1"].file_name,
        "%{mxc-runtime64_1_3_0_lib}": maca_libs["mxc-runtime64_1_3_0"].file_name,
        # "%{mcblas_lib}": maca_libs["mcblas"].file_name,
        # "%{mcfft_lib}": maca_libs["mcfft"].file_name,
        # "%{mcrand_lib}": maca_libs["mcrand"].file_name,
        "%{mccl_lib}": maca_libs["mccl"].file_name,
        # "%{mcsparse_lib}": maca_libs["mcsparse"].file_name,
        # "%{mctracer_lib}": maca_libs["mctracer"].file_name,
        # "%{mcsolver_lib}": maca_libs["mcsolver"].file_name,
        "%{copy_rules}": "\n".join(copy_rules),
        "%{maca_headers}": ('":maca-include",\n":metaxgpu-include",\n' +
                            mcrand_include),
    }

    repository_ctx.template(
        "maca/BUILD",
        tpl_paths["maca:BUILD"],
        repository_dict,
    )

    # Set up crosstool/

    cc = find_cc(repository_ctx)

    host_compiler_includes = get_cxx_inc_directories(repository_ctx, cc)

    host_compiler_prefix = get_host_environ(repository_ctx, _GCC_HOST_COMPILER_PREFIX, "/usr/bin")

    maca_defines = {}

    maca_defines["%{host_compiler_prefix}"] = host_compiler_prefix

    maca_defines["%{linker_bin_path}"] = maca_toolkit_path + "/mxgpu_llvm/bin"

    # For gcc, do not canonicalize system header paths; some versions of gcc
    # pick the shortest possible path for system includes when creating the
    # .d file - given that includes that are prefixed with "../" multiple
    # time quickly grow longer than the root of the tree, this can lead to
    # bazel's header check failing.
    maca_defines["%{extra_no_canonical_prefixes_flags}"] = "\"-fno-canonical-system-headers\""

    maca_defines["%{unfiltered_compile_flags}"] = to_list_of_strings([
        "-DTENSORFLOW_USE_MACA=1",
        "-DEIGEN_USE_MXCC",
    ])

    maca_defines["%{host_compiler_path}"] = "clang/bin/crosstool_wrapper_driver_is_not_gcc"

    maca_defines["%{cxx_builtin_include_directories}"] = to_list_of_strings(
        host_compiler_includes + _maca_include_path(repository_ctx, maca_config, bash_bin),
    )

    verify_build_defines(maca_defines)

    # Only expand template variables in the BUILD file
    repository_ctx.template(
        "crosstool/BUILD",
        tpl_paths["crosstool:BUILD.maca"],
        maca_defines,
    )

    # No templating of cc_toolchain_config - use attributes and templatize the
    # BUILD file.
    repository_ctx.template(
        "crosstool/cc_toolchain_config.bzl",
        tpl_paths["crosstool:mxcc_cc_toolchain_config.bzl"],
    )

    repository_ctx.template(
        "crosstool/clang/bin/crosstool_wrapper_driver_is_not_gcc",
        tpl_paths["crosstool:clang/bin/crosstool_wrapper_driver_maca"],
        {
            "%{cpu_compiler}": str(cc),
            "%{maca_path}": maca_toolkit_path,
            "%{mxcc_path}": maca_toolkit_path + "/mxgpu_llvm/bin/mxcc",
            "%{mxcc_env}": _mxcc_env(repository_ctx),
            "%{mcr_runtime_path}": maca_toolkit_path + "/lib",
            "%{mcr_runtime_library}": "hsa-runtime64",
            "%{maca_runtime_path}": maca_toolkit_path + "/lib",
            "%{maca_cl_library}": "mccl",
            "%{maca_runtime64_library}": "mxc-runtime64",
            "%{maca_runtime_library}": "mcruntime",
            "%{maca_compiler_library}": "mccompiler",
            "%{crosstool_verbose}": _crosstool_verbose(repository_ctx),
            "%{gcc_host_compiler_path}": str(cc),
        },
    )

    # Set up maca_config.h, which is used by
    # tensorflow/compiler/xla/stream_executor/dso_loader.cc.
    repository_ctx.template(
        "maca/maca/maca_config.h",
        tpl_paths["maca:maca_config.h"],
        {
            "%{maca_metaxgpu_targets}": ",".join(
                ["\"%s\"" % c for c in maca_config.metaxgpu_targets],
            ),
            "%{maca_toolkit_path}": maca_toolkit_path,
            "%{maca_version_number}": maca_config.maca_version_number,
            "%{mcruntime_version_number}": maca_config.mcruntime_version_number,
        },
    )

def _create_remote_maca_repository(repository_ctx, remote_config_repo):
    """Creates pointers to a remotely configured repo set up to build with maca."""
    _tpl(
        repository_ctx,
        "maca:build_defs.bzl",
        {
            "%{maca_is_configured}": "True",
            "%{gpu_is_configured}": "if_true",
            "%{maca_extra_copts}": _compute_maca_extra_copts(
                repository_ctx,
                [],  #_compute_capabilities(repository_ctx)
            ),
        },
    )
    repository_ctx.template(
        "maca/BUILD",
        config_repo_label(remote_config_repo, "maca:BUILD"),
        {},
    )
    repository_ctx.template(
        "maca/build_defs.bzl",
        config_repo_label(remote_config_repo, "maca:build_defs.bzl"),
        {},
    )
    repository_ctx.template(
        "maca/maca/maca_config.h",
        config_repo_label(remote_config_repo, "maca:maca/maca_config.h"),
        {},
    )
    repository_ctx.template(
        "crosstool/BUILD",
        config_repo_label(remote_config_repo, "crosstool:BUILD"),
        {},
    )
    repository_ctx.template(
        "crosstool/cc_toolchain_config.bzl",
        config_repo_label(remote_config_repo, "crosstool:cc_toolchain_config.bzl"),
        {},
    )
    repository_ctx.template(
        "crosstool/clang/bin/crosstool_wrapper_driver_is_not_gcc",
        config_repo_label(remote_config_repo, "crosstool:clang/bin/crosstool_wrapper_driver_is_not_gcc"),
        {},
    )

def _maca_autoconf_impl(repository_ctx):
    """Implementation of the maca_autoconf repository rule."""
    _create_local_maca_repository(repository_ctx)
    # if not _enable_maca(repository_ctx):
    #     _create_dummy_repository(repository_ctx)
    # elif get_host_environ(repository_ctx, _TF_MACA_CONFIG_REPO) != None:
    #     _create_remote_maca_repository(
    #         repository_ctx,
    #         get_host_environ(repository_ctx, _TF_MACA_CONFIG_REPO),
    #     )
    # else:
        # _create_local_maca_repository(repository_ctx)

_ENVIRONS = [
    _GCC_HOST_COMPILER_PATH,
    _GCC_HOST_COMPILER_PREFIX,
    "TF_NEED_MACA",
    "TF_NEED_CUDA",  # Needed by the `if_gpu_is_configured` macro
    _MACA_TOOLKIT_PATH,
    _TF_MACA_METAXGPU_TARGETS,
]

remote_maca_configure = repository_rule(
    implementation = _create_local_maca_repository,
    environ = _ENVIRONS,
    remotable = True,
    attrs = {
        "environ": attr.string_dict(),
        "_find_maca_config": attr.label(
            default = Label("//third_party/gpus:find_maca_config.py"),
        ),
    },
)

maca_configure = repository_rule(
    implementation = _maca_autoconf_impl,
    environ = _ENVIRONS + [_TF_MACA_CONFIG_REPO],
    attrs = {
        "_find_maca_config": attr.label(
            default = Label("//third_party/gpus:find_maca_config.py"),
        ),
    },
)
"""Detects and configures the local maca toolchain.

Add the following to your WORKSPACE FILE:

```python
maca_configure(name = "local_config_maca")
```

Args:
  name: A unique name for this workspace rule.
"""
