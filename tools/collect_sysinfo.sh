#!/usr/bin/env bash
set -euo pipefail

OUT=${1:-sysinfo_$(date +%Y%m%d_%H%M%S).log}
{
  echo "# uname"
  uname -a
  echo
  echo "# cpuinfo"
  cat /proc/cpuinfo | head -80
  echo
  echo "# meminfo"
  cat /proc/meminfo | head -40
  echo
  echo "# cmdline"
  cat /proc/cmdline
  echo
  echo "# dmesg tail"
  dmesg | tail -100
} > "$OUT"

echo "saved to $OUT"
