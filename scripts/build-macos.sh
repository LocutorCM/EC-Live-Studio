#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="${ROOT}/build"
if [[ "$(uname -s)" != "Darwin" ]]; then echo "Este script debe ejecutarse en macOS." >&2; exit 2; fi
if [[ "$(uname -m)" != "x86_64" ]]; then echo "Se requiere un Mac Intel x86_64." >&2; exit 2; fi
if [[ -z "${LIBOBS_ROOT:-}" ]]; then echo "Define LIBOBS_ROOT con una instalación libOBS compatible con Monterey." >&2; exit 2; fi
cmake -S "$ROOT" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release -DLIBOBS_ROOT="$LIBOBS_ROOT"
cmake --build "$BUILD_DIR" --config Release --parallel 2
echo "Compilación terminada: $BUILD_DIR"
