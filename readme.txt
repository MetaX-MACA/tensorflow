# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

#===========pull source code and local deps pkg.
mkdir workspace && cd workspace

# pull tensorflow
# gerrit 
git clone -b tensorflow_v2.13.1_dev_maca ssh://${username}@gerrit.metax-internal.com:29418/mcTensorFlow.git

# pull mcEigen
git clone -b master ssh://${username}@gerrit.metax-internal.com:29418/MACA/library/mcEigen.git 

# fComp:
git clone -b mlir4TF2.13.1 ssh://${username}@gerrit.metax-internal.com:29418/MXDT/fComp.git

# apply patch to fComp
cd fComp
git apply ../mcTensorFlow/fComp-Temporary.patch
cd ..


# download local package
wget https://minioapi.metax-internal.com/sw-compiler/distdir.tar.gz
tar -xvf distdir.tar.gz

#==========start build container (workspace dir)======================
# download docker images
docker pull sw-harbor-lg.mxcr.io/yywang/maca0507-jenkins@sha256:bf9b0afaa2388c4f1b47dbd97308d99716ddb1fed498cf5be43c1a4fb02cb9d9

# create docker
docker run -it --device=/dev/dri --device=/dev/mxcd  --group-add video  --network=host --security-opt seccomp=unconfined --security-opt apparmor=unconfined --shm-size '100gb' --ulimit memlock=-1  -d --name ${DOCKER_NAME} -v ${PWD_HOME}/workspace:/workspace ${IMAGE_ID} /bin/bash
# USE "docker images" to get the ${IMAGE_ID}

#initiate cu-bridge
cd /opt/maca-20260507/tools/cu-bridge/tools
./pre_make

#switch python
conda activate tf2131_py38

#==========Please enter the mcTensorflow root directory and execute the following command==========
cd mcTensorFlow

#set env, install deps packages(include bazel),replace eigen3 and modify wrapper config.
# wirte enviroment variables(as below) to ~/.bashrc
echo -e "\nexport CUBRIDGE_HOME=/root" \
"\nexport CUCC_PATH=/opt/maca/tools/cu-bridge" \
"\nexport CUDA_PATH=/root/cu-bridge/CUDA_DIR" \
"\nexport LD_LIBRARY_PATH=/opt/maca/lib:/opt/maca/ompi/lib:/opt/maca/ucx/lib:/opt/mxdriver/lib" \
"\nexport LIBRARY_PATH=/opt/mxdriver/lib" \
"\nexport MACA_CLANG_PATH=/opt/maca/mxgpu_llvm/bin" \
"\nexport MACA_PATH=/opt/maca" \
"\nexport TF_CUDA_PATHS=/root/cu-bridge/CUDA_DIR" \
"\nexport PATH=\${MACA_PATH}/tools/cu-bridge/tools:\${PATH}" \
"\nexport MACA_PATH_SRC=/opt/maca-20260507" \
"\nexport TF_CUDA_COMPUTE_CAPABILITIES=7.0" \
"\nexport WCUDA_DEBUG=1" >> ~/.bashrc

# install deps packages(include bazel),replace eigen3 and modify wrapper config
source pre_run.sh

# enable env vars
. pre_make

# modify files under MACA SDK
sed -i "s/__shfl_down_sync((maca_uint64_t)maskUL, var, laneDelta, width)/static_cast<T>(__shfl_down_sync((maca_uint64_t)maskUL, var, laneDelta, width))/" $MACA_PATH/mxgpu_llvm/lib/clang/19/include/__clang_maca_device_functions.h

#enable cuda and gcc config option.
./configure
# ROCm support: N
# CUDA support: y
# TensorRT support: N
# use clang as CUDA compiler: N
# Please specify which gcc should be used by nvcc as the host compiler: /usr/bin/gcc
# configure ./WORKSPACE for Android builds? [y/N]: N
# for other options with default values, simply press Enter.

**PLEASE confirm that GCC_HOST_COMPILER_PATH="/usr/bin/gcc" in .tf_configure.bazelrc**

**PLEASE check you have maca_tests/jenkins/cases/scripts/clang_wrapper.sh and clang++_wrapper.sh

#bazel build
bazel clean --expunge

bazel build --config=cuda --config=nonccl //tensorflow/tools/pip_package:build_pip_package --subcommands --verbose_failures --jobs=90 --local_cpu_resources=96 --local_ram_resources=473000 --experimental_use_sandboxfs=false --spawn_strategy=local --action_env=MACA_PATH="$MACA_PATH" --action_env=MACA_CLANG_PATH="$MACA_CLANG_PATH" --action_env=CC=/workspace/mcTensorFlow/maca_tests/jenkins/cases/scripts/clang_wrapper.sh --action_env=CXX=/workspace/mcTensorFlow/maca_tests/jenkins/cases/scripts/clang++_wrapper.sh --action_env=GCC_HOST_COMPILER_PATH=/workspace/mcTensorFlow/maca_tests/jenkins/cases/scripts/clang_wrapper.sh --linkopt="-fuse-ld=/workspace/mcTensorFlow/tools/mold-2.40.4-x86_64-linux/bin/mold" --linkopt="-Wl,--undefined-version" --cxxopt=-O3
# if you want to use cache, you can add --disk_cache=/PATH/YOU/WANT/TO/SAVE (Ex. --disk_cache=/workspace/.bazel_cache) behind the "bazel build"

# if you dont have clang_wrapper.sh, you can use the following commands
bazel build --config=cuda --config=nonccl //tensorflow/tools/pip_package:build_pip_package  --subcommands --verbose_failures --action_env=MACA_CLANG_PATH=$MACA_CLANG_PATH  --action_env=MACA_PATH=$MACA_PATH

# And add the following parameters as needed
#  --jobs=90 --local_cpu_resources=96 --local_ram_resources=473000 --experimental_use_sandboxfs=false  --spawn_strategy=local 
# --linkopt="-fuse-ld=/workspace/mcTensorFlow/tools/mold-2.40.4-x86_64-linux/bin/mold" --linkopt="-Wl,--undefined-version" --cxxopt=-O3


#generate whl
touch bazel-bin/tensorflow/tools/pip_package/build_pip_package.runfiles/org_tensorflow/LICENSE
./bazel-bin/tensorflow/tools/pip_package/build_pip_package ./tensorflow_whl/

#Then you can find *.whl in mcTensorFlow/tensorflow_whl
