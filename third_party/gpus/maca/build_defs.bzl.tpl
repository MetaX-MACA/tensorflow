# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

# Macros for building MACA code.
def if_maca(if_true, if_false = []):
    """Shorthand for select()'ing on whether we're building with maca.

    Returns a select statement which evaluates to if_true if we're building
    with maca enabled.  Otherwise, the select statement evaluates to if_false.

    """
    return select({
        "@local_config_maca//maca:using_mxcc": if_true,
        "//conditions:default": if_false
    })


def maca_default_copts():
    """Default options for all maca compilations."""
    return if_maca(["-x", "maca"] + %{maca_extra_copts})

def maca_copts(opts = []):
    """Gets the appropriate set of copts for (maybe) maca compilation.

      If we're doing maca compilation, returns copts for our particular maca
      compiler.  If we're not doing maca compilation, returns an empty list.

      """
    return maca_default_copts() + select({
        "//conditions:default": [],
        "@local_config_maca//maca:using_mxcc": ([
            "",
        ]),
    }) + if_maca_is_configured(opts)

def maca_gpu_architectures():
    """Returns a list of supported GPU architectures."""
    return %{maca_gpu_architectures}

def maca_version_number():
    """Returns a list of supported GPU architectures."""
    return %{maca_version_number}

def if_metaxgpu_is_configured(if_true, if_false = []):
    """Tests if maca was enabled during the configure process.

    Unlike if_maca(), this does not require that we are building
    with --config=maca or --config=cuda, respectively. Used to allow non-GPU
    code to depend on maca libraries.

    """
    #return True
    return select({"//conditions:default": %{gpu_is_configured}})

def if_maca_is_configured(x):
    """Tests if the maca was enabled during the configure process.

    Unlike if_maca(), this does not require that we are building with
    --config=maca. Used to allow non-maca code to depend on maca libraries.
    """
    if %{maca_is_configured}:
      return select({"//conditions:default": x})
    return select({"//conditions:default": []})

def maca_library(copts = [], **kwargs):
    """Wrapper over cc_library which adds default maca options."""
    native.cc_library(copts = maca_default_copts() + copts, **kwargs)


