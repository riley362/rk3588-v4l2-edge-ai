#!/usr/bin/env bash
set -euo pipefail

DEV=${1:-/dev/video0}

v4l2-ctl --list-devices || true
v4l2-ctl -d "$DEV" --all
v4l2-ctl -d "$DEV" --list-formats-ext
