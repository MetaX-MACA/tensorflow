# Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

"""Provides the repository macro to import Eigen."""

load("//third_party:repo.bzl", "tf_http_archive", "tf_mirror_urls")

def repo():
    """Imports Eigen."""

    # Attention: tools parse and update these lines.
    # LINT.IfChange
    #EIGEN_COMMIT = "b0f877f8e01e90a5b0f3a79d46ea234899f8b499"
    EIGEN_SHA256 = "aff642b1f164c31d2ea5ebe77069d12a8c24a631f88a629593bcbf99fcd468e4"
    # LINT.ThenChange(//tensorflow/lite/tools/cmake/modules/eigen.cmake)

    tf_http_archive(
        name = "eigen_archive",
        build_file = "//third_party/eigen3:eigen_archive.BUILD",
        sha256 = "a121e6c28be8d4714c00901fbf08a869a3e7c6a93c5c3608e5c4c62145fe9578",
        #strip_prefix = "eigen-{commit}".format(commit = EIGEN_COMMIT),
	urls = tf_mirror_urls("https://localhost/eigen.tar.gz"),
    )
