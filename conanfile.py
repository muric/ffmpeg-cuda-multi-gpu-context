from conan import ConanFile


class DecoderConan(ConanFile):
    """Root conanfile — только для `conan install`, не для export."""

    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        if self.settings.os == "Macos":
            self.requires("spdlog/1.12.0")
            self.requires("ffmpeg/9.0.2@self-muradyan/stable")
            self.requires("ffnvcodec/12.0.16.0@self-muradyan/stable")
        else:
            self.requires("spdlog/1.12.0")
            self.requires("ffmpeg/9.0.2@self-muradyan/stable")
            self.requires("libva/2.14@self-muradyan/stable")
            self.requires("media-driver/22.3.1@self-muradyan/stable")
            self.requires("ffnvcodec/12.0.16.0@self-muradyan/stable")
            self.requires("amf/v1.4.30@self-muradyan/stable")

    def configure(self):
        if self.settings.os == "Macos":
            self.options["ffmpeg"].with_nvcodec = False
            self.options["ffmpeg"].with_vaapi = False
            self.options["ffmpeg"].with_amf = False
            self.options["ffmpeg"].fPIC = True
            self.options["ffmpeg"].shared = True
            self.options["ffmpeg"].postproc = False
            self.options["ffmpeg"].zlib = False
            self.options["ffmpeg"].bzlib = False
            self.options["ffmpeg"].lzma = False
            self.options["ffmpeg"].iconv = False
            self.options["ffmpeg"].freetype = False
            self.options["ffmpeg"].openjpeg = False
            self.options["ffmpeg"].openh264 = False
            self.options["ffmpeg"].opus = False
            self.options["ffmpeg"].vorbis = False
            self.options["ffmpeg"].with_libx264 = True
            self.options["ffmpeg"].with_libx265 = True
            self.options["ffmpeg"].vpx = True
            self.options["ffmpeg"].mp3lame = False
            self.options["ffmpeg"].fdk_aac = True
            self.options["ffmpeg"].webp = False
            self.options["ffmpeg"].openssl = False
            self.options["ffmpeg"].alsa = False
            self.options["ffmpeg"].pulse = False
            self.options["ffmpeg"].xcb = False
            self.options["ffmpeg"].protocols = True
            self.options["ffmpeg"].network = True
            self.options["ffmpeg"].outdev_sdl = False
            self.options["ffmpeg"].nonfree = True
            self.options["ffmpeg"].pthreads = True
            self.options["ffmpeg"].qsv = False
            self.options["ffmpeg"].with_vulkan = False
        else:
            self.options["ffmpeg"].with_nvcodec = False
            self.options["ffmpeg"].with_vaapi = True
            self.options["ffmpeg"].with_amf = True
            self.options["ffmpeg"].fPIC = True
            self.options["ffmpeg"].shared = True
            self.options["ffmpeg"].postproc = False
            self.options["ffmpeg"].zlib = False
            self.options["ffmpeg"].bzlib = False
            self.options["ffmpeg"].lzma = False
            self.options["ffmpeg"].iconv = False
            self.options["ffmpeg"].freetype = False
            self.options["ffmpeg"].openjpeg = False
            self.options["ffmpeg"].openh264 = False
            self.options["ffmpeg"].opus = False
            self.options["ffmpeg"].vorbis = False
            self.options["ffmpeg"].with_libx264 = True
            self.options["ffmpeg"].with_libx265 = True
            self.options["ffmpeg"].vpx = True
            self.options["ffmpeg"].mp3lame = False
            self.options["ffmpeg"].fdk_aac = False
            self.options["ffmpeg"].webp = False
            self.options["ffmpeg"].openssl = False
            self.options["ffmpeg"].alsa = False
            self.options["ffmpeg"].pulse = False
            self.options["ffmpeg"].xcb = False
            self.options["ffmpeg"].protocols = True
            self.options["ffmpeg"].network = True
            self.options["ffmpeg"].outdev_sdl = False
            self.options["ffmpeg"].nonfree = True
            self.options["ffmpeg"].pthreads = True
            self.options["ffmpeg"].qsv = False
            self.options["ffmpeg"].with_vulkan = False
            self.options["media-driver"].enable_kernels = True
