#!/bin/bash 
# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.


#export env
#export MACA_CLANG_PATH=/workspace/llvm-project/release/bin
export MACA_CLANG_PATH=/opt/maca/mxgpu_llvm/bin
export MACA_PATH=/opt/maca
export MACA_PATH_SRC=/opt/maca-3.3.1
#export MACA_LLVM19_CLANG_PATH="/workspace/llvm19_sdk/opt/maca-20250901/mxgpu_llvm/bin"
export CUBRIDGE_HOME=/root
export TF_CUDA_PATHS=${CUBRIDGE_HOME}/cu-bridge/CUDA_DIR
export TF_CUDA_COMPUTE_CAPABILITIES=7.0
export WCUDA_DEBUG=1

export PATH=${MACA_PATH}/tools/cu-bridge/tools:${PATH}
# export PATH=/workspace/soft/cu-bridge/tools:${PATH}
if [ -L /opt/maca ]; then
  rm /opt/maca
fi

# replace apt-mirror source.
# sed -e 's@http.*com/ubuntu@http://repo.metax-tech.com/r/ubuntu@g' \
#  -e 's@http.*cn/ubuntu@http://repo.metax-tech.com/r/ubuntu@g' \
#  -i.bak /etc/apt/sources.list
# apt-get update

# apt install -y python3-pip pkg-config patchelf unzip build-essential libdbus-glib-1-dev libgirepository1.0-dev
if [ ! -f /usr/bin/python ];then
ln -s /usr/bin/python3 /usr/bin/python
fi
#install bazel
yum install -y python3-pip pkg-config patchelf unzip build-essential dbus-glib-devel gobject-introspection-devel gobject-introspectionss
bash /workspace/distdir/bazel-5.3.0-installer-linux-x86_64.sh --user --bin=/usr/local/bin --base=$HOME/.bazel

# install pkgs.
pip3 install --upgrade pip -i https://repo.metax-tech.com/r/pypi/simple --trusted-host repo.metax-tech.com
pip3 config set global.index https://repo.metax-tech.com/r/pypi/pypi
pip3 config set global.index-url https://repo.metax-tech.com/r/pypi/simple
pip3 config set install.trusted-host repo.metax-tech.com

pip3 install setuptools==69.1.0
pip3 install numpy==1.24.3 Keras-Preprocessing==1.1.2 packaging==23.2 six==1.9.0 wheel==0.42.0 requests

#replace eigen3 and modify wrapper config.
python3 prepareMACA_local.py

