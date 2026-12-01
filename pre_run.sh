#!/bin/bash 
# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

#export env
export MACA_PATH=/opt/maca
export MACA_PATH_SRC=/opt/maca-20241112.215
#export MACA_CLANG_PATH=/workspace/distdir/llvm-project/release/bin
export CUBRIDGE_HOME=/tmp
export TF_CUDA_PATHS=${CUBRIDGE_HOME}/cu-bridge/CUDA_DIR
export TF_CUDA_COMPUTE_CAPABILITIES=7.0
export WCUDA_DEBUG=1
export MACA_LLVM_PATH=${MACA_PATH}/mxgpu_llvm
export CUCC_PATH=${MACA_PATH}/tools/cu-bridge
export PATH=${MACA_PATH}/bin:${MACA_LLVM_PATH}/bin:${CUCC_PATH}/tools:${CUCC_PATH}/bin:${PATH}

export CUDA_PATH=$CUBRIDGE_HOME/cu-bridge/CUDA_DIR
export PATH=$CUBRIDGE_HOME/cu-bridge/bin:$CUDA_PATH/bin:$PATH

# TensorFlow
# TF_LIB=${CONDA_PREFIX}/lib/python3.8/site-packages/tensorflow\
PY_PACKAGE_PATH=$(python -c "import sysconfig; print(sysconfig.get_path('purelib'))")
TF_LIB=${PY_PACKAGE_PATH}/tensorflow

export LD_LIBRARY_PATH=${TF_LIB}:${LD_LIBRARY_PATH}
# MACA LIB
export LD_LIBRARY_PATH=${MACA_PATH}/lib:${MACA_LLVM_PATH}/lib:${MACA_PATH}/ucx/lib:${MACA_PATH}/ompi/lib:${CUBRIDGE_HOME}/cu-bridge/CUDA_DIR/lib64:${LD_LIBRARY_PATH}

# install pkgs.
pip3 install --upgrade pip -i https://repo.metax-tech.com/r/pypi/simple --trusted-host repo.metax-tech.com
pip3 config set global.index https://repo.metax-tech.com/r/pypi/pypi
pip3 config set global.index-url https://repo.metax-tech.com/r/pypi/simple
pip3 config set install.trusted-host repo.metax-tech.com

pip3 install -r /workspace/distdir/requirements.txt
pip install setuptools==60.0

#replace eigen3 and modify wrapper config.
# python3 prepare.py
