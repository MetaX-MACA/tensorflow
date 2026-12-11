#!/bin/bash 
# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.


#export env
export MACA_PATH=/opt/maca
if [ $# -ge 1 ]; then
    export MACA_PATH_SRC="$1"
else
    export MACA_PATH_SRC="/opt/maca-3.3.1"
fi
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
yum install -y python3-pip pkg-config patchelf unzip dbus-glib-devel
yum install -y gobject-introspection-devel gobject-introspection
# yum install -y httpd24-curl httpd24-libcurl-devel
# source /opt/rh/httpd24/enable

#install bazel
bash /workspace/distdir/bazel-0.26.1-installer-linux-x86_64.sh --user --bin=/usr/local/bin --base=$HOME/.bazel

# install pkgs.
pip install --upgrade pip -i https://repo.metax-tech.com/r/pypi/simple --trusted-host repo.metax-tech.com
pip config set global.index https://repo.metax-tech.com/r/pypi/pypi
pip config set global.index-url https://repo.metax-tech.com/r/pypi/simple
pip config set install.trusted-host repo.metax-tech.com

#pip3 install -r /workspace/distdir/requirements.txt
pip install setuptools==41.0.0
pip install numpy==1.16.6 Keras-Preprocessing==1.1.2 packaging==20.9 six==1.10.0 enum34==1.1.10 wheel==0.31.1 requests future==0.17.1 mock protobuf==3.6.1

#replace eigen3 and modify wrapper config.
python3 prepareMACA.py
