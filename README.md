# ffmpeg-cuda-multi-gpu-context

Примеры HW-декодирования видео (H.264/HEVC) через FFmpeg 5.1 на разных GPU:
**AMD (AMF)**, **NVIDIA (CUDA/cuvid)**, **Intel (VAAPI)**.

Сборка через **Conan 2** + CMake.

## Структура проекта

```
ffmpeg-cuda-multi-gpu-context/
├── CMakeLists.txt              # корневой CMake (find_package, CUDAToolkit)
├── conanfile.py                # manifest зависимостей для `conan install .`
├── conan-export.sh             # экспорт всех conan-рецептов
├── .clang-tidy                 # конфиг clang-tidy
├── .github/workflows/build.yml # CI: build + clang-tidy
├── ffmpeg-lib/
│   ├── CMakeLists.txt          # 2 executable: decode_amf, decode_cuda
│   ├── decode_amf.cpp          # пример HW-декодирования через AMF (AMD)
│   └── decode.cpp              # пример HW-декодирования через CUDA (NVIDIA)
└── conan-recipe/
    ├── amf/                    # AMD Media Framework headers (header-only)
    ├── ffmpeg/                 # FFmpeg 5.1 (с --enable-amf, --enable-cuda, --enable-vaapi)
    ├── ffnvcodec/              # NVIDIA nv-codec-headers (header-only)
    ├── libva/                  # VA-API
    ├── media-driver/           # Intel iHD media driver
    └── igdgmm/                 # Intel GMM library
```

## Требования

- **OS:** Linux (Ubuntu 22.04+ проверено в CI)
- **Conan 2.x** (`pip install "conan>=2,<3"`)
- **CMake 3.15+**
- **GCC 11+**
- **GPU драйверы:**
  - AMD: драйвер с AMF (Radeon, входит в стандартный драйвер AMD)
  - NVIDIA: CUDA Toolkit (для `decode_cuda`, опционально)
  - Intel: libva + media-driver (iHD)

## Сборка

```bash
# 1. Экспорт conan-рецептов (amf, ffmpeg, ffnvcodec, libva, media-driver, igdgmm)
bash conan-export.sh

# 2. Создать conan profile (один раз)
conan profile detect

# 3. Установить зависимости + собрать ffmpeg
conan install . --output-folder=build --build=missing -s build_type=Release

# 4. Configure + build
cmake -B build -G "Unix Makefiles" \
  -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

Результат:
- `build/ffmpeg-lib/decode_amf` — AMF-декодер (всегда)
- `build/ffmpeg-lib/decode_cuda` — CUDA-декодер (только если установлен CUDA Toolkit)

## Использование

```bash
# Декодирование через AMF (AMD GPU)
./build/ffmpeg-lib/decode_amf input.mp4 output-prefix
# → output-prefix-0000.pgm, output-prefix-0001.pgm, ...

# Декодирование через CUDA (NVIDIA GPU)
./build/ffmpeg-lib/decode_cuda input.mp4 output-prefix
```

Вход: `.mp4`, `.h264`, `.hevc`. Выход: PGM-файлы (Y-плоскость).
При 10-bit контенте (P010) кадры пропускаются (PGM 8-bit).

## Опции FFmpeg (conanfile.py)

| Опция | Linux | Описание |
|-------|-------|----------|
| `with_amf` | `True` | AMF-декодер (AMD) |
| `with_vaapi` | `True` | VAAPI-декодер (Intel/AMD) |
| `with_cuda` | `False` | CUDA-декодер (NVIDIA) |
| `shared` | `True` | shared-библиотеки |
| `with_libx264` | `True` | x264-энкодер |
| `with_libx265` | `True` | x265-энкодер |
| `with_vulkan` | `False` | Vulkan |
| `qsv` | `False` | Intel QuickSync |

## CI (GitHub Actions)

`.github/workflows/build.yml`:
- **build-linux** — checkout → conan export → conan install → cmake → build → verify decode_amf
- **lint** — clang-tidy на `decode_amf.cpp` (после build)

Запуск: push на main + pull_request.

## Рецепты Conan

| Рецепт | Версия | Назначение |
|---------|--------|------------|
| `ffmpeg/5.1@self-muradyan/stable` | 5.1 | FFmpeg (AMF+CUDA+VAAPI) |
| `amf/v1.4.30@self-muradyan/stable` | v1.4.30 | AMF headers (header-only) |
| `ffnvcodec/12.0.16.0@self-muradyan/stable` | 12.0.16.0 | NVIDIA nv-codec-headers (header-only) |
| `libva/2.14@self-muradyan/stable` | 2.14 | VA-API |
| `media-driver/22.3.1@self-muradyan/stable` | 22.3.1 | Intel iHD media driver |
| `igdgmm/22.1.2@self-muradyan/stable` | 22.1.2 | Intel GMM |
