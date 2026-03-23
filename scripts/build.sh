#!/usr/bin/env bash

set -euo pipefail

start_time=$(date +%s)
echo "Build started at $(date '+%-I:%M:%S %p')."

SCRIPT=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT")
BUILD_TREE=$(realpath "$SCRIPT_DIR/../build")

NUM_PROCS=$(getconf _NPROCESSORS_ONLN || true)
if ! [[ "$NUM_PROCS" =~ ^[0-9]+$ ]]; then
  NUM_PROCS=16
fi

export CMAKE_BUILD_PARALLEL_LEVEL="$NUM_PROCS"
cmake --build "$BUILD_TREE" -j "$NUM_PROCS"

echo "Build succeeded at $(date '+%-I:%M:%S %p')."

end_time=$(date +%s)
elapsed_time=$((end_time - start_time))
elapsed_formatted=$(printf '%02d:%02d:%02d' $((elapsed_time / 3600)) $((elapsed_time % 3600 / 60)) $((elapsed_time % 60)))
echo "Elapsed: $elapsed_formatted."
