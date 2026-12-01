# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

## How to build TensorFlow

在VDI编译tensorflow需要离线编译，目前已配置了docker环境，用户可以在docker中进行编译开发，配置如下：

1.内网中，有tensorflow的docker环境包（ft_cuda.tar），需要将其load：
```
docker load -i ft_cuda.tar
```

2.然后启动docker， 命令如下：
```
docker run -it --name xxx  -v $local_projet_path:/workspace/mcTensorFlow  mxcr.io/dev-hpc/tensorflow-build:2.13-python3.8-offline /bin/bash
```
其中 xxx为用户需要命名，$local_projet_path为本地tensorflow工程路径。

3.编译tensorflow命令如下：
```
bazel build --config=cuda --config=nonccl //tensorflow/tools/pip_package:build_pip_package --distdir=/root/distdir
```
