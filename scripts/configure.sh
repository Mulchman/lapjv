#!/usr/bin/env bash

set -euo pipefail

start_time=$(date +%s)
echo "Configure started at $(date '+%-I:%M:%S %p')."

SCRIPT=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT")
BUILD_TREE=$(realpath "$SCRIPT_DIR/../build")
SOURCE_TREE=$(realpath "$SCRIPT_DIR/..")

CMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE:-${VCPKG_ROOT:-}/scripts/buildsystems/vcpkg.cmake}
CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX:-"$SCRIPT_DIR/../build/install"}
CMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE:-Release}
VCPKG_TARGET_TRIPLET=${VCPKG_TARGET_TRIPLET:-x64-linux-release}

while getopts ":i:b:t:" opt; do
  case $opt in
    i) CMAKE_INSTALL_PREFIX=$OPTARG ;;
    b) CMAKE_BUILD_TYPE=$OPTARG ;;
    t) CMAKE_TOOLCHAIN_FILE=$OPTARG ;;
    \?) echo "Invalid option: -$OPTARG" >&2; exit 1 ;;
    :) echo "Option -$OPTARG requires an argument" >&2; exit 1 ;;
  esac
done

CMAKE_INSTALL_PREFIX=$(realpath -m "$CMAKE_INSTALL_PREFIX")

if [ ! -f "$CMAKE_TOOLCHAIN_FILE" ]; then
  echo "Error: CMake toolchain file not found at $CMAKE_TOOLCHAIN_FILE!"
  echo "Set VCPKG_ROOT or pass -t to configure.sh."
  exit 1
fi

echo "BUILD_TREE: $BUILD_TREE"
echo "SOURCE_TREE: $SOURCE_TREE"
echo "CMAKE_TOOLCHAIN_FILE: $CMAKE_TOOLCHAIN_FILE"
echo "CMAKE_INSTALL_PREFIX: $CMAKE_INSTALL_PREFIX"
echo "CMAKE_BUILD_TYPE: $CMAKE_BUILD_TYPE"
echo "VCPKG_TARGET_TRIPLET: $VCPKG_TARGET_TRIPLET"

cmake -B "$BUILD_TREE" -S "$SOURCE_TREE" \
  -DVCPKG_TARGET_TRIPLET="$VCPKG_TARGET_TRIPLET" \
  -DCMAKE_TOOLCHAIN_FILE="$CMAKE_TOOLCHAIN_FILE" \
  -DCMAKE_INSTALL_PREFIX="$CMAKE_INSTALL_PREFIX" \
  -DCMAKE_BUILD_TYPE="$CMAKE_BUILD_TYPE" \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON

echo "Configure succeeded at $(date '+%-I:%M:%S %p')."

end_time=$(date +%s)
elapsed_time=$((end_time - start_time))
elapsed_formatted=$(printf '%02d:%02d:%02d' $((elapsed_time / 3600)) $((elapsed_time % 3600 / 60)) $((elapsed_time % 60)))
echo "Elapsed: $elapsed_formatted."
