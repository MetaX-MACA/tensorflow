# 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

# Copyright 2020 The TensorFlow Authors. All Rights Reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
# ==============================================================================
"""Prints maca library and header directories and versions found on the system.

The script searches for maca library and header files on the system, inspects
them to determine their version and prints the configuration to stdout.
The path to inspect is specified through an environment variable (MACA_PATH).
If no valid configuration is found, the script prints to stderr and
returns an error code.

The script takes the directory specified by the MACA_PATH environment variable.
The script looks for headers and library files in a hard-coded set of
subdirectories from base path of the specified directory. If MACA_PATH is not
specified, then "/opt/maca" is used as it default value

"""

import io
import os
import re
import sys


class ConfigError(Exception):
  pass


def _get_default_maca_path():
  return "/opt/maca"


def _get_maca_install_path():
  """Determines and returns the maca installation path."""
  maca_install_path = _get_default_maca_path()
  if "MACA_PATH" in os.environ:
    maca_install_path = os.environ["MACA_PATH"]
  return maca_install_path


def _get_header_version(path, name):
  """Returns preprocessor defines in C header file."""
  for line in io.open(path, "r", encoding="utf-8"):
    match = re.match(r"%s:+(\d+)" % name, line)
    if match:
      value = match.group(1)
      return int(value)

  raise ConfigError('#define "{}" is either\n'.format(name) +
                    "  not present in file {} OR\n".format(path) +
                    "  its value is not an integer literal")


def _find_maca_config(maca_install_path):

  def maca_version_numbers(path):
    possible_version_files = [
        "Version.txt",  # Version:20240507-957
    ]
    version_file = None
    for f in possible_version_files:
      version_file_path = os.path.join(path, f)
      if os.path.exists(version_file_path):
        version_file = version_file_path
        break
    if not version_file:
      raise ConfigError(
          "maca version file not found in {}".format(possible_version_files))

    major = _get_header_version(version_file, "Version")
    return major

  major = maca_version_numbers(maca_install_path)

  maca_config = {
      "maca_version_number": major 
  }

  return maca_config


def _find_mcruntime_config(maca_install_path):

  def mcruntime_version_number(path):
    possible_version_files = [
        "Version.txt",  # Version:20240507-957
    ]
    version_file = None
    for f in possible_version_files:
      version_file_path = os.path.join(path, f)
      if os.path.exists(version_file_path):
        version_file = version_file_path
        break
    if not version_file:
      raise ConfigError("MACA Runtime version file not found in {}".format(
          possible_version_files))

    # This header file has an explicit #define for MACA_VERSION
    # Retreive the major + minor and re-calculate here, since we do not
    # want get into the business of parsing arith exprs
    major = _get_header_version(version_file, "Version")
    return major

  mcruntime_config = {
      "mcruntime_version_number": mcruntime_version_number(maca_install_path) 
  }

  return mcruntime_config

def _find_mcblas_config(maca_install_path):

  def mcblas_version_numbers(path):
    possible_version_files = [
        "Version.txt",  # Version:20240507-957
    ]
    version_file = None
    for f in possible_version_files:
      version_file_path = os.path.join(path, f)
      if os.path.exists(version_file_path):
        version_file = version_file_path
        break
    if not version_file:
      raise ConfigError(
          "mcblas version file not found in {}".format(
              possible_version_files))
    major = _get_header_version(version_file, "Version")
    return major

  major = mcblas_version_numbers(maca_install_path)

  mcblas_config = {
      "mcblas_version_number": major
  }

  return mcblas_config


def _find_mcrand_config(maca_install_path):

  def mcrand_version_number(path):
    possible_version_files = [
        "Version.txt",  # Version:20240507-957
    ]
    version_file = None
    for f in possible_version_files:
      version_file_path = os.path.join(path, f)
      if os.path.exists(version_file_path):
        version_file = version_file_path
        break
    if not version_file:
      raise ConfigError(
          "mcrand version file not found in {}".format(possible_version_files))
    version_number = _get_header_version(version_file, "Version")
    return version_number

  mcrand_config = {
      "mcrand_version_number": mcrand_version_number(maca_install_path)
  }

  return mcrand_config


def _find_mcfft_config(maca_install_path):

  def mcfft_version_numbers(path):
    possible_version_files = [
        "Version.txt",  # Version:20240507-957
    ]
    version_file = None
    for f in possible_version_files:
      version_file_path = os.path.join(path, f)
      if os.path.exists(version_file_path):
        version_file = version_file_path
        break
    if not version_file:
      raise ConfigError(
          "mcfft version file not found in {}".format(possible_version_files))
    major = _get_header_version(version_file, "Version")
    return major

  major = mcfft_version_numbers(maca_install_path)

  mcfft_config = {
      "mcfft_version_number": major
  }

  return mcfft_config

def _find_mcsolver_config(maca_install_path):

  def mcsolver_version_numbers(path):
    possible_version_files = [
        "Version.txt",  # maca 5.2
    ]
    version_file = None
    for f in possible_version_files:
      version_file_path = os.path.join(path, f)
      if os.path.exists(version_file_path):
        version_file = version_file_path
        break
    if not version_file:
      raise ConfigError("mcsolver version file not found in {}".format(
          possible_version_files))
    major = _get_header_version(version_file, "Version")
    return major

  major = mcsolver_version_numbers(maca_install_path)

  mcsolver_config = {
      "mcsolver_version_number": major
  }

  return mcsolver_config


def find_maca_config():
  """Returns a dictionary of maca components config info."""
  maca_install_path = _get_maca_install_path()
  if not os.path.exists(maca_install_path):
    raise ConfigError(
        'Specified MXCC_PATH "{}" does not exist'.format(maca_install_path))

  result = {}

  result["maca_toolkit_path"] = maca_install_path

  exec_parent = os.path.dirname(os.path.dirname(os.getcwd()))
  result["execroot_path"] = os.path.join(exec_parent, "execroot")
  result.update(_find_maca_config(maca_install_path))
  result.update(_find_mcruntime_config(maca_install_path))
  # result.update(_find_mcblas_config(maca_install_path))
  # result.update(_find_mcrand_config(maca_install_path))
  # result.update(_find_mcfft_config(maca_install_path))
  # result.update(_find_mctracer_config(maca_install_path))
  # result.update(_find_mcsparse_config(maca_install_path))
  # result.update(_find_mcsolver_config(maca_install_path))

  return result


def main():
  try:
    for key, value in sorted(find_maca_config().items()):
      print("%s: %s" % (key, value))
  except ConfigError as e:
    sys.stderr.write("\nERROR: {}\n\n".format(str(e)))
    sys.exit(1)


if __name__ == "__main__":
  main()
