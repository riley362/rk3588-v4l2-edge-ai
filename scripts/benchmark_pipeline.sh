#!/usr/bin/env bash
set -euo pipefail

APP=${1:-../apps/pipeline_demo/pipeline_demo}

if [ ! -x "$APP" ]; then
  echo "Application not found or not executable: $APP"
  exit 1
fi

/usr/bin/time -v "$APP" | tee pipeline_benchmark.log
