cmake_minimum_required(VERSION 3.15)

if(APPLE)
    set(CMAKE_C_COMPILER "/usr/bin/clang")
    set(CMAKE_CXX_COMPILER "/usr/bin/clang++")
    set(QT_CREATOR_SKIP_PACKAGE_MANAGER_SETUP ON)
endif()

get_filename_component(ProjectId ${CMAKE_CURRENT_SOURCE_DIR} NAME)
string(REPLACE " " "_" ProjectId ${ProjectId})
project(${ProjectId})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(
    -Wunused
    -Wextra
    -Wpedantic
    -Wcast-align
    -Wcast-qual
    -Wconversion
    -Wctor-dtor-privacy
    -Wenum-compare
    -Wfloat-equal
    -Wnon-virtual-dtor
    -Woverloaded-virtual
    -Wredundant-decls
    -Wsign-promo
    -Wno-deprecated
    -Wno-deprecated-declarations
)

# configuration
#############################################################################################
#conan

include(conan.cmake)
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    conan_cmake_run(REQUIRES
            spdlog/1.12.0
            libfdk_aac/2.0.2
            ffmpeg/5.1@self-muradyan/stable
            ffnvcodec/12.0.16.0@self-muradyan/stable
            BASIC_SETUP CMAKE_TARGETS
            BUILD missing
            OPTIONS
            ffmpeg/*:with_freetype=False
            ffmpeg/*:fPIC=True
            ffmpeg/*:shared=True
            ffmpeg/*:postproc=False
            ffmpeg/*:zlib=False
            ffmpeg/*:bzlib=False
            ffmpeg/*:lzma=False
            ffmpeg/*:iconv=False
            ffmpeg/*:freetype=False
            ffmpeg/*:openjpeg=False
            ffmpeg/*:openh264=False
            ffmpeg/*:opus=False
            ffmpeg/*:vorbis=False
            ffmpeg/*:x264=True
            ffmpeg/*:x265=True
            ffmpeg/*:vpx=True
            ffmpeg/*:mp3lame=False
            ffmpeg/*:fdk_aac=True
            ffmpeg/*:webp=False
            ffmpeg/*:openssl=False
            ffmpeg/*:alsa=False
            ffmpeg/*:pulse=False
            ffmpeg/*:xcb=False
            ffmpeg/*:protocols=True
            ffmpeg/*:network=True
            ffmpeg/*:outdev_sdl=False
            ffmpeg/*:nonfree=True
            ffmpeg/*:disable_autodetect=False
            ffmpeg/*:with_cuda=False
            ffmpeg/*:with_vaapi=False
            ffmpeg/*:pthreads=True
            ffmpeg/*:vpx=True
            ffmpeg/*:qsv=False
            ffmpeg/*:with_vulkan=False
        )
else()
    conan_cmake_run(REQUIRES
            spdlog/1.12.0
            ffmpeg/5.1@self-muradyan/stable
            libva/2.14@self-muradyan/stable
            media-driver/22.3.1@self-muradyan/stable
            ffnvcodec/12.0.16.0@self-muradyan/stable
            amf/v1.4.30@self-muradyan/stable
            BASIC_SETUP CMAKE_TARGETS
            BUILD missing
            OPTIONS
            ffmpeg/*:with_freetype=False
            ffmpeg/*:fPIC=True
            ffmpeg/*:shared=True
            ffmpeg/*:postproc=False
            ffmpeg/*:zlib=False
            ffmpeg/*:bzlib=False
            ffmpeg/*:lzma=False
            ffmpeg/*:iconv=False
            ffmpeg/*:freetype=False
            ffmpeg/*:openjpeg=False
            ffmpeg/*:openh264=False
            ffmpeg/*:opus=False
            ffmpeg/*:vorbis=False
            ffmpeg/*:x264=True
            ffmpeg/*:x265=True
            ffmpeg/*:vpx=True
            ffmpeg/*:mp3lame=False
            ffmpeg/*:fdk_aac=False
            ffmpeg/*:webp=False
            ffmpeg/*:openssl=False
            ffmpeg/*:alsa=False
            ffmpeg/*:pulse=False
            ffmpeg/*:with_vaapi=True
            ffmpeg/*:with_vdpau=False
            ffmpeg/*:xcb=False
            ffmpeg/*:protocols=True
            ffmpeg/*:network=True
            ffmpeg/*:outdev_sdl=False
            ffmpeg/*:nonfree=True
            #ffmpeg/*:with_cuda=False
            ffmpeg/*:disable_autodetect=False
            ffmpeg/*:pthreads=True
            ffmpeg/*:vpx=True
            ffmpeg/*:qsv=False
            ffmpeg/*:with_vulkan=False
            ffmpeg/*:with_amf=True
            media-driver/*:enable_kernels=True
        )
endif()

set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -s")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -s")

# CUDAToolkit нужен только для decode.cpp (h264_cuvid).
# Для decode_amf.cpp (AMF) CUDA не требуется.
if(NOT APPLE)
    find_package(CUDAToolkit QUIET)
    if(CUDAToolkit_FOUND)
        message(STATUS "CUDAToolkit found: ${CUDAToolkit_VERSION}")
    else()
        message(WARNING "CUDAToolkit not found — decode_cuda target will be skipped")
    endif()
endif()

add_subdirectory(ffmpeg-lib)
