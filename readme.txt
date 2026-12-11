# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

#===========pull source code and local deps pkg.
mkdir workspace && cd workspace

# pull tensorflow
git clone -b mx_1.15 http://pdegit.metax-internal.com/pde-hpc/tensorflow.git 

#download local package
wget https://minioapi.metax-internal.com/pde-ai/build_deps/tensorflow/tensorflow_1.15_distdir.tar.gz
tar -xvf distdir.tar.gz


#==========Please enter the tensorflow root directory and execute the following command==========
#set env, install deps packages(include bazel),replace eigen3 and modify wrapper config.
source pre_run_local.sh

#generate cu-bridge and register env.
. pre_make

#enable cuda and gcc config option.
./configure

#bazel build
bazel clean --expunge
bazel build --config=cuda --config=opt --config=v1 --distdir=/workspace/distdir --subcommands --verbose_failures //tensorflow/tools/pip_package:build_pip_package

#generate whl
touch bazel-bin/tensorflow/tools/pip_package/build_pip_package.runfiles/org_tensorflow/LICENSE
./bazel-bin/tensorflow/tools/pip_package/build_pip_package /tmp/tensorflow_pkg

./bazel-bin/tensorflow/tools/pip_package/build_pip_package ./tensorflow_whl/
