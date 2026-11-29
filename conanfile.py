from conan import ConanFile


class DecoderConan(ConanFile):
    """Root conanfile — только для `conan install`, не для export."""

    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        if self.settings.os == "Macos":
            self.requires("spdlog/1.12.0")
            self.requires("ffmpeg/9.0.2@self-muradyan/stable")
        else:
            self.requires("spdlog/1.12.0")
            self.requires("ffmpeg/9.0.2@self-muradyan/stable")
            self.requires("libva/2.14@self-muradyan/stable")
            self.requires("media-driver/22.3.1@self-muradyan/stable")
            self.requires("amf/v1.4.30@self-muradyan/stable")

    def configure(self):
        if self.settings.os == "Macos":
            self.options["ffmpeg"].fPIC = True
            self.options["ffmpeg"].shared = True
            self.options["ffmpeg"].postproc = False
            self.options["ffmpeg"].with_zlib = False
            self.options["ffmpeg"].with_bzip2 = False
            self.options["ffmpeg"].with_lzma = False
            self.options["ffmpeg"].with_libiconv = False
            self.options["ffmpeg"].with_freetype = False
            self.options["ffmpeg"].with_openjpeg = False
            self.options["ffmpeg"].with_openh264 = False
            self.options["ffmpeg"].with_opus = False
            self.options["ffmpeg"].with_vorbis = False
            self.options["ffmpeg"].with_libx264 = True
            self.options["ffmpeg"].with_libx265 = True
            self.options["ffmpeg"].with_libvpx = True
            self.options["ffmpeg"].with_libmp3lame = False
            self.options["ffmpeg"].with_libfdk_aac = True
            self.options["ffmpeg"].with_libwebp = False
            self.options["ffmpeg"].with_ssl = False
            self.options["ffmpeg"].with_libalsa = False
            self.options["ffmpeg"].with_pulse = False
            self.options["ffmpeg"].with_xcb = False
            self.options["ffmpeg"].with_nvcodec = False
            self.options["ffmpeg"].with_vaapi = False
            self.options["ffmpeg"].with_amf = False
            self.options["ffmpeg"].with_vulkan = False
        else:
            self.options["ffmpeg"].fPIC = True
            self.options["ffmpeg"].shared = True
            self.options["ffmpeg"].postproc = False
            self.options["ffmpeg"].with_zlib = False
            self.options["ffmpeg"].with_bzip2 = False
            self.options["ffmpeg"].with_lzma = False
            self.options["ffmpeg"].with_libiconv = False
            self.options["ffmpeg"].with_freetype = False
            self.options["ffmpeg"].with_openjpeg = False
            self.options["ffmpeg"].with_openh264 = False
            self.options["ffmpeg"].with_opus = False
            self.options["ffmpeg"].with_vorbis = False
            self.options["ffmpeg"].with_libx264 = True
            self.options["ffmpeg"].with_libx265 = True
            self.options["ffmpeg"].with_libvpx = True
            self.options["ffmpeg"].with_libmp3lame = False
            self.options["ffmpeg"].with_libfdk_aac = False
            self.options["ffmpeg"].with_libwebp = False
            self.options["ffmpeg"].with_ssl = False
            self.options["ffmpeg"].with_libalsa = False
            self.options["ffmpeg"].with_pulse = False
            self.options["ffmpeg"].with_xcb = False
            self.options["ffmpeg"].with_nvcodec = False
            self.options["ffmpeg"].with_vaapi = True
            self.options["ffmpeg"].with_amf = True
            self.options["ffmpeg"].with_vulkan = False
            self.options["media-driver"].enable_kernels = True
