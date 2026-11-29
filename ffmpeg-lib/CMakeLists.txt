# Каждый декодер-пример — отдельный executable.
# decode_amf.cpp требует только ffmpeg (AMF линкуется к системной libamfcore).
# decode.cpp требует CUDA::cuda_driver (h264_cuvid) — только если CUDAToolkit найден.

# --- AMF (AMD) ---
find_package(ffmpeg REQUIRED)
find_package(amf REQUIRED)
add_executable(decode_amf decode_amf.cpp)
target_link_libraries(decode_amf
    PRIVATE ffmpeg::ffmpeg
    PRIVATE amf::amf
    PRIVATE spdlog::spdlog
)

# --- CUDA (NVIDIA) — только если CUDAToolkit доступен ---
if(CUDAToolkit_FOUND)
    add_executable(decode_cuda decode.cpp)
    target_include_directories(decode_cuda PRIVATE ${CUDAToolkit_INCLUDE_DIRS})
    target_link_libraries(decode_cuda
        PRIVATE CUDA::cuda_driver
        PRIVATE ffmpeg::ffmpeg
        PRIVATE spdlog::spdlog
    )
else()
    message(STATUS "decode_cuda skipped: CUDAToolkit not found")
endif()
