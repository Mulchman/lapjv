#!/usr/bin/env bash

set -euo pipefail

start_time=$(date +%s)
echo "Clean started at $(date '+%-I:%M:%S %p')."

SCRIPT=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT")
ROOT_DIR=$(realpath "$SCRIPT_DIR/..")

rm -f "$ROOT_DIR/compile_commands.json"
rm -rf "$ROOT_DIR/.cache"
rm -rf "$ROOT_DIR/build"

echo "Clean succeeded at $(date '+%-I:%M:%S %p')."

end_time=$(date +%s)
elapsed_time=$((end_time - start_time))
elapsed_formatted=$(printf '%02d:%02d:%02d' $((elapsed_time / 3600)) $((elapsed_time % 3600 / 60)) $((elapsed_time % 60)))
echo "Elapsed: $elapsed_formatted."
