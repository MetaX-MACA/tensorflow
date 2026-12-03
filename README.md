## 0 概述

TensorFlow 是一款流行的端到端开源机器学习平台，被广泛用于深度学习训练、推理以及从研究到生产的完整链路。

本工程在 TensorFlow 2.13.1 的基础上增加了对沐曦 (MetaX，https://www.metax-tech.com/) GPU 的支持。MetaX GPU 提供了和 CUDA 生态高度兼容的软件栈，包括驱动、编译器以及各类算子库，用户可以使用和 CUDA 类似的方式完成对 TensorFlow 2.13.1 的 MetaX GPU backend 支持。

- 代码分支：`mx/master-2.13.1`
- 依赖软件栈：MACA SDK（示例版本 mc20260507）、distdir、mcEigen、fComp
- 推荐环境：Ubuntu 20.04 及以上、Python 3.8

## 1 安装

安装前需要首先完成 MetaX 软件栈的环境准备，包括驱动、编译器和算子库。推荐直接使用已集成 TensorFlow 编译环境的 docker 镜像；如需自行构建，请参考第 2 节源码编译。

### 1.1 docker 环境

#### 1.1.1 下载镜像

推荐登录[沐曦开发者社区](https://developer.metax-tech.com/developer/index)，搜索“tensorflow”，在 MXC600 分类下筛选框架版本 2.13.1，选择与运行环境匹配的镜像（截图中示例为 `tensorflow2:2.13.1-maca.ai3.10.1.2-py310-kylinv11-amd64`，另有 ubuntu24.04 版本可选），点击“docker pull 命令复制”获取拉取命令，如下图所示：

![](./docs/img/tf2-docker-image.png)


#### 1.1.2 加载镜像

注意下面的 `--device=/dev/dri --device=/dev/mxcd --group-add video` 选项，如果没有添加可能无法使用容器内的 maca 环境。

```shell
docker load -i ft_cuda.tar
docker run \
  -it \
  --device=/dev/dri \
  --device=/dev/mxcd \
  --device=/dev/infiniband \
  --group-add video \
  --network=host \
  --uts=host \
  --ipc=host \
  --privileged=true \
  --security-opt seccomp=unconfined \
  --security-opt apparmor=unconfined \
  --shm-size '500gb' \
  --ulimit memlock=-1 \
  --name ${DOCKER_NAME} -v ${PWD_HOME}/workspace:/workspace \
  ${IMAGE_ID} /bin/bash
```

使用 `docker images` 获取 `${IMAGE_ID}`。

### 1.2 发布包

如果已有对应版本的镜像文件，则无需单独下载发布包。如果没有，可以登录[沐曦开发者社区](https://developer.metax-tech.com/developer/index)，在资源中心搜索“tensorflow”，下载与运行环境匹配的发布包（截图中示例为 `maca-tensorflow2-2.13.1-py310-3.10.1.2-linux-x86_64.tar.xz`），页面提供“wget 命令复制”“pip 安装指导”和“复制 MD5”：

![](./docs/img/tf2-release-package.png)

也可以参考第 2 节从源码编译，构建结束后在 `tensorflow_whl/` 目录下生成 `*.whl` 安装包：

```shell
python -m pip install tensorflow-2.13.1*.whl
```

安装后可以通过以下方式验证安装是否成功。

执行验证命令：

```shell
python -c "import tensorflow as tf; print(tf.__version__); print(tf.config.list_physical_devices('GPU'))"
```

能够正确打印 TensorFlow 版本号与 MetaX GPU 设备列表，即表明安装成功。

## 2 源码编译

### 2.1 代码准备

拉取 tensorflow 及准备依赖的本地组件。

```shell
mkdir workspace && cd workspace

# pull tensorflow
git clone -b mx/master-2.13.1 https://github.com/MetaX-MACA/tensorflow.git

# 将镜像里自带的依赖（distdir、mcEigen和fComp）迁移到跟tensorflow同目录

### 2.2 安装环境

推荐使用 Python 3.8 + Ubuntu 20.04 及以上版本环境构建。执行构建脚本时会通过 pip 源拉取安装相关依赖包，请确保当前环境支持该功能。

### 2.3 编译


#### 2.3.1 安装依赖包与初始化

```shell
cd tensorflow

# 查看maca安装版本号
ll /opt/maca

# 进入pre_run_local.sh修改maca版本 export MACA_PATH_SRC=/opt/maca-20261115
# install deps packages(include bazel), replace eigen3 and modify wrapper config
source pre_run_local.sh

# enable env vars
source pre_make

# modify files under MACA SDK
sed -i "s/__shfl_down_sync((maca_uint64_t)maskUL, var, laneDelta, width)/static_cast<T>(__shfl_down_sync((maca_uint64_t)maskUL, var, laneDelta, width))/" $MACA_PATH/mxgpu_llvm/lib/clang/19/include/__clang_maca_device_functions.h

sed -i '150a\
    __MACA_HOSTDEVICE__ operator unsigned long() const { return static_cast<unsigned long>(__bfloat162uint_rz(*this)); }\
    __MACA_HOSTDEVICE__ __maca_bfloat16 &operator=(unsigned long val) { __x = __uint2bfloat16_rn(static_cast<unsigned int>(val)).__x; return *this; }\
\
    __MACA_HOSTDEVICE__ __maca_bfloat16 &operator=(unsigned char val) { __x = __uint2bfloat16_rn(static_cast<unsigned int>(val)).__x; return *this; }\
\
    __MACA_HOSTDEVICE__ operator long() const { return static_cast<long>(__bfloat162ll_rz(*this)); }\
    __MACA_HOSTDEVICE__ __maca_bfloat16 &operator=(long val) { __x = __ll2bfloat16_rn(static_cast<long long>(val)).__x; return *this; }\
\
    __MACA_HOSTDEVICE__ operator signed char() const { return static_cast<signed char>(__bfloat162int_rz(*this)); }\
    __MACA_HOSTDEVICE__ __maca_bfloat16 &operator=(signed char val) { __x = __int2bfloat16_rn(static_cast<int>(val)).__x; return *this; }' $MACA_PATH/include/common/maca_bfloat16.hpp
```

#### 2.3.2 执行 configure

```shell
./configure
```

按以下选项配置：

```text
ROCm support: N
CUDA support: y
TensorRT support: N
use clang as CUDA compiler: N
Please specify which gcc should be used by nvcc as the host compiler: /usr/bin/gcc
configure ./WORKSPACE for Android builds? [y/N]: N
```

其余选项直接回车使用默认值。


#### 2.3.3 bazel build

```shell
bazel clean --expunge

bazel build --config=cuda --config=nonccl //tensorflow/tools/pip_package:build_pip_package \
--distdir=/workspace/distdir --subcommands --verbose_failures --action_env=MACA_CLANG_PATH=$MACA_CLANG_PATH \
--action_env=MACA_PATH=$MACA_PATH \
--action_env=CUCC_TARGETS="xcore1000,xcore1089,xcore1500,xcore1501,xcore1008,xcore1600"
```

如果需要使用编译缓存，可以在命令后追加 `--disk_cache=/PATH/YOU/WANT/TO/SAVE`（例如 `--disk_cache=/workspace/.bazel_cache`）。


```

#### 2.3.4 生成 whl

```shell
touch bazel-bin/tensorflow/tools/pip_package/build_pip_package.runfiles/org_tensorflow/LICENSE
./bazel-bin/tensorflow/tools/pip_package/build_pip_package ./tensorflow_whl/
```

构建成功后可以在 `tensorflow/tensorflow_whl` 目录下找到以 `tensorflow-2.13.1*.whl` 命名的 wheel 安装包。


### 常见问题

1. "GCC_HOST_COMPILER_PATH 配置不正确"

   解决方法：检查 `.tf_configure.bazelrc` 中 `GCC_HOST_COMPILER_PATH="/usr/bin/gcc"`，或在 bazel 命令中显式指定 `--action_env=GCC_HOST_COMPILER_PATH=...`。

2. "找不到 clang_wrapper.sh / clang++_wrapper.sh"

   解决方法：确认 `maca_tests/jenkins/cases/scripts/` 下的 wrapper 脚本存在；若不存在，改用 2.3.4 节中的简化 bazel 命令。

3. "编译过程中内存或 CPU 资源不足"

   解决方法：调小 `--jobs`、`--local_cpu_resources`、`--local_ram_resources`，或改用 `--spawn_strategy=local`。

4. "无法访问外网导致依赖下载失败"

   解决方法：使用 2.4 节离线编译方式，配合 `--distdir=/workspace/distdir` 指定本地依赖目录。

5. "__shfl_down_sync 相关编译错误"

   解决方法：确认已执行 2.3.2 节中针对 `__clang_maca_device_functions.h` 的 `sed` 修补命令。
