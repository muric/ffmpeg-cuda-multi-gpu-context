from conan import ConanFile
from conan.tools.scm import Git
from conan.tools.files import (copy,
    export_conandata_patches)
import os

class amfConan(ConanFile):
    name = "amf"
    version = "v1.4.30"
    settings = "os", "compiler", "arch", "build_type"
    description = "AMF codec headers for ffmpeg"
    build_policy = "missing"
    exports = "conandata.yml"
    amf_header = "amf/public/include/"

    def source(self):
        # У AMF нет релизных tarball'ов — только git repo.
        # fetch_commit: init + fetch --depth 1 <commit> + checkout FETCH_HEAD
        # (вместо полного clone — repo тяжёлый, нужен один зафиксированный commit).
        git = Git(self)
        git.fetch_commit(**self.conan_data["sources"][self.version])

    def build(self):
        self.output.info("Header only package, skipping build")

    def package(self):
        # ffmpeg configure: check_cpp_condition amf "AMF/core/Version.h"
        # → хедеры должны быть в include/AMF/core/Version.h
        copy(self, "*", os.path.join(self.build_folder, self.amf_header), os.path.join(self.package_folder, "include"))

    def package_info(self):
        self.cpp_info.includedirs = ["include"]

    def package_id(self):
        self.info.clear()