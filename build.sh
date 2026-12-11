# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

./configure
bazel build --config=cuda --config=opt --config=v1 --distdir=/workspace/distdir --explain=./explain.log --subcommands --verbose_failures //tensorflow/tools/pip_package:build_pip_package
execroot下: ./bazel-bin/tensorflow/tools/pip_package/build_pip_package ~/local/tensorflow
pip install xxx.whl
export LD_LIBRARAY=$LD_LIBRARY_PATH:/opt/conda/envs/tensorflow/lib/python2.7/site-packages/tensorflow_core
nohup bazel test -c opt --config=cuda --distdir=/workspace/distdir --test_timeout=500 --cache_test_results=yes --test_summary=detailed --test_output=all --local_test_jobs=8 $(bazel query 'kind(test, siblings(tests(//tensorflow/python/kernel_tests:stack_op_test)))') &
bazel test -c opt --config=cuda --distdir=/workspace/distdir --test_timeout=500 --cache_test_results=no --test_summary=detailed --test_output=all //tensorflow/python/kernel_tests:conv1d_test --test_env=MACA_LAUNCH_BLOCKING=1 --test_env=MCDNN_LOG_ENABLE=1 --test_env=MCDNN_LOG_LEVEL=5 --test_env=MCDNN_LOG_BACKDOOR=1
bazel test -c opt --config=cuda --distdir=/workspace/distdir --test_timeout=500 --test_summary=detailed --test_output=all //tensorflow/python/kernel_tests:bias_op_test --test_arg=-k --test_arg=BiasAddTest.testGradientTensor3D --test_env=TF_CPP_MIN_LOG_LEVEL=0 --test_env=TF_CPP_VMODULE=op_kernel=2,executor=2,kernel_factory=2
nohup bazel test -c opt --config=cuda --distdir=/workspace/distdir --test_timeout=600 --cache_test_results=yes --test_summary=short --test_output=errors --local_test_jobs=8 --flaky_test_attempts=1 $(bazel query 'kind(test, siblings(tests(//tensorflow/python/kernel_tests:stack_op_test)))') &
CUDA_VISIBLE_DEVICES=0 TF_CPP_MIN_LOG_LEVEL=0 TF_CPP_MAX_VLOG_LEVEL=2 python gather_test.py