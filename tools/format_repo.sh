#!/usr/bin/env bash
set -euo pipefail

find . -name "*.c" -o -name "*.h" | xargs -r clang-format -i
