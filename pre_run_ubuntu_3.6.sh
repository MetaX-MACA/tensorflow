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

#replace apt-mirror source.
sed -e 's@http.*com/ubuntu@http://repo.metax-tech.com/r/ubuntu@g' \
  -e 's@http.*cn/ubuntu@http://repo.metax-tech.com/r/ubuntu@g' \
  -i.bak /etc/apt/sources.list
apt-get update

# replace apt-mirror source.
apt install -y python3-pip pkg-config patchelf unzip libdbus-glib-1-dev gobject-introspection-devel gobject-introspection
# source /opt/rh/httpd24/enable

#install bazel
bash /workspace/distdir/bazel-0.26.1-installer-linux-x86_64.sh --user --bin=/usr/local/bin --base=$HOME/.bazel

# install pkgs.
pip install --upgrade pip -i https://repo.metax-tech.com/r/pypi/simple --trusted-host repo.metax-tech.com
pip config set global.index https://repo.metax-tech.com/r/pypi/pypi
pip config set global.index-url https://repo.metax-tech.com/r/pypi/simple
pip config set install.trusted-host repo.metax-tech.com

#pip3 install -r /workspace/distdir/requirements.txt
pip install setuptools==39.1.0
pip install numpy==1.14.5 Keras-Preprocessing==1.1.2 packaging==20.9 six==1.9.0 wheel==0.31.1 requests protobuf==3.6.1 dataclasses==0.8

git config --global url.http://git.sha-dc01.metax-tech.com/mirrors/rules_go.git.insteadof https://github.com/bazelbuild/rules_go.git
git config --global url.http://git.sha-dc01.metax-tech.com/mirrors/rules_docker.git.insteadof https://github.com/bazelbuild/rules_docker.git
git config --global url.http://git.sha-dc01.metax-tech.com/mirrors/rules_closure.git.insteadof https://github.com/bazelbuild/rules_closure.git

#replace eigen3 and modify wrapper config.
python3 prepareMACA.py
