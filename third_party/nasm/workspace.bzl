# 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

"""loads the nasm library, used by TF."""

load("//third_party:repo.bzl", "third_party_http_archive")

def repo():
    third_party_http_archive(
        name = "nasm",
        urls = [
            "http://repo.sha-dc01.metax-tech.com/_/res/pkg/tf_115/nasm-2.13.03.tar.bz2",
            "https://storage.googleapis.com/mirror.tensorflow.org/www.nasm.us/pub/nasm/releasebuilds/2.13.03/nasm-2.13.03.tar.bz2",
        ],
        sha256 = "63ec86477ad3f0f6292325fd89e1d93aea2e2fd490070863f17d48f7cd387011",
        strip_prefix = "nasm-2.13.03",
        build_file = "//third_party/nasm:BUILD.bazel",
        system_build_file = "//third_party/nasm:BUILD.system",
    )
