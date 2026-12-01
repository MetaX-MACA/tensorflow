# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

import json
import os
import shutil
import subprocess

jsons = ['conf.json','conf_gnu.json','conf_gnu_bazel.json','conf_bazel.json']

add_cond = 	[{
			"match": "-DGOOGLE_CUDA",
			"filter":[
			],
			"replacer":[
			],
			"adder":[
                "-DEIGEN_USE_MACA"
			]
		}]

add_runtime = [
    		{
			"match": "device_tracer.cc$",
			"filter": [],
			"replacer": [],
			"adder": ["--include cuda_runtime.h"]
		},
		{
			"match": "gpu_device.cc$",
			"filter": [],
			"replacer": [],
			"adder": ["--include cuda_runtime.h"]
		},
		{
			"match": "cuda_sparse.cc$",
			"filter": [],
			"replacer": [],
			"adder": ["--include cuda_runtime.h"]
		},
		{
			"match": "cufft_stub.cc$",
			"filter": [],
			"replacer": [],
			"adder": ["--include cuda_runtime.h"]
		},
		{
			"match": "cuda_blas_utils.cc$",
			"filter": [],
			"replacer": [],
			"adder": ["--include cuda_runtime.h"]
		}

]

maca_path_src = os.environ.get('MACA_PATH_SRC')
maca_path_dst = os.environ.get('MACA_PATH')
cubridge_path = os.environ.get('CUBRIDGE_HOME')

if os.path.exists(maca_path_dst):
	shutil.rmtree(maca_path_dst)
	print("dir {} removed".format(maca_path_dst))
else:
	print("dir {} not exists".format(maca_path_dst) )

print('src MACA_PATH:', maca_path_src)
print('dir MACA_PATH:', maca_path_dst)
print('copying MACA_PATH')
shutil.copytree(maca_path_src, maca_path_dst, symlinks=True)
os.system('chmod -R 777 ' + maca_path_dst)
    
wcuda_bin = maca_path_dst + '/tools/cu-bridge/bin/'

print('remake conf*.json ......')
#change json
for conf in jsons:
    with open(wcuda_bin + conf) as f:
        conf_data = json.load(f)
    condation = conf_data['condition']

    if conf =='conf_gnu.json' or conf =='conf_gnu_bazel.json' :
        conf_data['condition'] = condation + add_runtime + add_cond
    else:
        conf_data['condition'] = condation  + add_cond

    all_adder = conf_data['all']['adder']
    new_alladder = []
    for add in all_adder:
        if "MACA_PATH" not in add and "CUDA_PATH" not in add:
            new_alladder.append(add)
    conf_data['all']['adder'] = new_alladder

    with open(wcuda_bin + conf, 'w') as f:
        json.dump(conf_data, f, indent=4)


# git clone eigen3.3.9
print('git clone eigen3......')
os.chdir(maca_path_dst + '/include')
if os.path.exists('./eigen3'):
	shutil.rmtree('eigen3')
os.system('cp -rd /workspace/mcEigen eigen3')
print("==eigen3 dir: {}".format(os.getcwd()))


maca_tar_gz = '/tmp/maca.tar.gz'
if os.path.exists(maca_tar_gz):
    try:
        os.remove(maca_tar_gz)
        print("file {} delete!".format(maca_tar_gz))
    except OSError as e:
        print("file {} ERROR {e}".format(maca_tar_gz))
else:
    print("file {} not exist!!!!!".format(maca_tar_gz))

eigen_tar_gz = '/tmp/eigen.tar.gz'
if os.path.exists(eigen_tar_gz):
    try:
        os.remove(eigen_tar_gz)
        print("file {} delete!".format(eigen_tar_gz))
    except OSError as e:
        print("file {} ERROR {e}".format(eigen_tar_gz))
else:
    print("file {} not exist!!!!!".format(eigen_tar_gz))