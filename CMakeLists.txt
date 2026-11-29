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
#conan 2

# Conan 2: toolchain и deps генерируются отдельно (conan install), здесь только find_package.
# Запуск сборки:
#   conan install . --output-folder=build --build=missing -s build_type=Release
#   cmake --preset conan-release
#   cmake --build build

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/conan_toolchain.cmake")
    include("${CMAKE_CURRENT_SOURCE_DIR}/build/conan_toolchain.cmake")
endif()

find_package(spdlog REQUIRED)
# ffmpeg::ffmpeg подключается в ffmpeg-lib/CMakeLists.txt через CMakeDeps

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
