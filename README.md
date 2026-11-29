# ffmpeg-cuda-multi-gpu-context

Примеры HW-декодирования видео (H.264/HEVC) через FFmpeg 9.0.2 на разных GPU.

> **Важно:** это **пример/погонка**, не production-код. Основное отличие от conan-center-index — **поддержка AMF (AMD)**, которой нет в стандартном рецепте conan-center. Рецепт ffmpeg патчен: добавлена опция `with_amf` + `--enable-amf` + зависимость от `amf/v1.4.30`.

## Что здесь есть

- **AMF (AMD)** — `with_amf` патч в ffmpeg-рецепте (уникально, в conan-center нет)
- **CUDA (NVIDIA)** — `with_nvcodec` (из conan-center)
- **VAAPI (Intel/AMD)** — `with_vaapi` (из conan-center)
- **VDPAU (NVIDIA)** — `with_vdpau` (из conan-center)

## Структура

```
├── CMakeLists.txt              # корневой CMake
├── conanfile.py                # manifest зависимостей (conan install .)
├── conan-export.sh             # экспорт conan-рецептов
├── .clang-tidy                 # конфиг clang-tidy
├── .github/workflows/build.yml # CI: build + clang-tidy
├── ffmpeg-lib/
│   ├── decode_amf.cpp          # пример: HW-декодирование через AMF (AMD)
│   └── decode.cpp              # пример: HW-декодирование через CUDA (NVIDIA)
└── conan-recipe/
    ├── amf/                    # AMF headers (header-only, git clone)
    ├── ffmpeg/                 # FFmpeg 9.0.2 (conan-center + патч with_amf)
    ├── ffnvcodec/              # NVIDIA nv-codec-headers (header-only)
    ├── libva/                  # VA-API
    ├── media-driver/           # Intel iHD media driver
    └── igdgmm/                 # Intel GMM
```

## Сборка

```bash
# 1. Экспорт conan-рецептов
bash conan-export.sh

# 2. Conan profile (один раз)
conan profile detect

# 3. Зависимости + сборка ffmpeg
conan install . --output-folder=build --build=missing -s build_type=Release

# 4. CMake + build
cmake -B build -G "Unix Makefiles" \
  -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

Результат:
- `build/ffmpeg-lib/decode_amf` — AMF-декодер
- `build/ffmpeg-lib/decode_cuda` — CUDA-декодер (если установлен CUDA Toolkit)

## Использование

```bash
# AMF (AMD GPU)
./build/ffmpeg-lib/decode_amf input.mp4 output-prefix
# → output-prefix-0000.pgm, ...

# CUDA (NVIDIA GPU)
./build/ffmpeg-lib/decode_cuda input.mp4 output-prefix
```

## Патч with_amf в ffmpeg-рецепте

Conan-center **не поддерживает AMF**. В `conan-recipe/ffmpeg/all/conanfile.py` добавлено:

| Место | Что |
|-------|-----|
| `options` | `"with_amf": [True, False]` |
| `default_options` | `"with_amf": False` |
| `config_options()` | `del self.options.with_amf` для non-Linux/Windows/FreeBSD |
| `requirements()` | `self.requires("amf/v1.4.30@self-muradyan/stable", visible=False)` |
| `generate()` | `opt_enable_disable("amf", ...)` → `--enable-amf` |
| `package_info()` | `avcodec.requires.append("amf::amf")` |

## Рецепты Conan

| Рецепт | Версия | Источник |
|---------|--------|----------|
| `ffmpeg/9.0.2@self-muradyan/stable` | 9.0.2 | conan-center + патч AMF |
| `amf/v1.4.30@self-muradyan/stable` | v1.4.30 | header-only (git clone) |
| `ffnvcodec/12.0.16.0@self-muradyan/stable` | 12.0.16.0 | header-only (git clone) |
| `libva/2.14@self-muradyan/stable` | 2.14 | autotools |
| `media-driver/22.3.1@self-muradyan/stable` | 22.3.1 | cmake |
| `igdgmm/22.1.2@self-muradyan/stable` | 22.1.2 | cmake |
