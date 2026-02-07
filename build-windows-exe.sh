#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ZIG_BIN="$ROOT_DIR/zig-linux-x86_64-0.13.0/zig"

if [[ ! -x "$ZIG_BIN" ]]; then
  echo "Missing Zig binary at: $ZIG_BIN"
  echo "Download: https://ziglang.org/download/0.13.0/zig-linux-x86_64-0.13.0.tar.xz"
  exit 1
fi

"$ZIG_BIN" c++ \
  -target x86_64-windows-gnu \
  -O2 \
  -static \
  "$ROOT_DIR/prime_dvorak_live.cpp" \
  -o "$ROOT_DIR/prime-dvorak-live.exe" \
  -luser32

echo "Built: $ROOT_DIR/prime-dvorak-live.exe"
