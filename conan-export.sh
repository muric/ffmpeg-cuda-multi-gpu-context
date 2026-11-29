#!/usr/bin/env bash
set -euo pipefail

# Conan 2: export всех рецептов.
# Запуск: bash conan-export.sh (из корня проекта)

cd conan-recipe/amf/all
conan export . --name=amf --version=v1.4.30 --user=self-muradyan --channel=stable
cd ../../ffmpeg/all
conan export . --name=ffmpeg --version=9.0.2 --user=self-muradyan --channel=stable
cd ../../ffnvcodec/all
conan export . --name=ffnvcodec --version=12.0.16.0 --user=self-muradyan --channel=stable
cd ../../media-driver/all
conan export . --name=media-driver --version=22.3.1 --user=self-muradyan --channel=stable
cd ../../libva/all
conan export . --name=libva --version=2.14 --user=self-muradyan --channel=stable
cd ../../igdgmm/all
conan export . --name=igdgmm --version=22.1.2 --user=self-muradyan --channel=stable

echo "All recipes exported."
