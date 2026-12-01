#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="${ROOT}/build"

fail() { printf 'ERROR: %s\n' "$*" >&2; exit 2; }
info() { printf '==> %s\n' "$*"; }

[[ "$(uname -s)" == "Darwin" ]] || fail "Este script debe ejecutarse en macOS."
[[ "$(uname -m)" == "x86_64" ]] || fail "Esta compilación está configurada para Mac Intel (x86_64)."

MACOS_VERSION="$(sw_vers -productVersion)"
MACOS_MAJOR="${MACOS_VERSION%%.*}"
(( MACOS_MAJOR >= 12 )) || fail "Se requiere macOS 12 Monterey o posterior; detectado: ${MACOS_VERSION}."

command -v cmake >/dev/null 2>&1 || fail "Falta CMake. Instálalo antes de compilar."
command -v xcrun >/dev/null 2>&1 || fail "Faltan Xcode Command Line Tools."

if [[ -z "${LIBOBS_ROOT:-}" ]]; then
  fail "Define LIBOBS_ROOT. Puede apuntar a libobs.framework o a un prefijo de desarrollo que incluya obs.h."
fi

if [[ -z "${SIMDE_INCLUDE_DIR:-}" ]]; then
  if command -v brew >/dev/null 2>&1 && brew list --versions simde >/dev/null 2>&1; then
    SIMDE_INCLUDE_DIR="$(brew --prefix simde)/include"
  else
    fail "Falta SIMDe. Instálalo con: brew install simde; después define SIMDE_INCLUDE_DIR al directorio include."
  fi
fi
[[ -f "${SIMDE_INCLUDE_DIR}/simde/x86/sse2.h" ]] || fail "No se encontró simde/x86/sse2.h en ${SIMDE_INCLUDE_DIR}."
if [[ -z "${Qt6_DIR:-}" ]]; then
  info "Qt6_DIR no está definido; CMake intentará encontrar Qt 6 automáticamente."
fi

info "Sistema: macOS ${MACOS_VERSION} · Intel x86_64"
info "libOBS: ${LIBOBS_ROOT}"
info "Configurando EC Live Studio con destino mínimo macOS 12.0..."

CMAKE_ARGS=(
  -DCMAKE_BUILD_TYPE=Release
  -DCMAKE_OSX_ARCHITECTURES=x86_64
  -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0
  -DSIMDE_INCLUDE_DIR="$SIMDE_INCLUDE_DIR"
  -DLIBOBS_ROOT="$LIBOBS_ROOT"
)
if [[ -n "${EC_QT_FRAMEWORK_DIR:-}" ]]; then
  CMAKE_ARGS+=("-DEC_QT_FRAMEWORK_DIR=$EC_QT_FRAMEWORK_DIR")
fi
if [[ -n "${Qt6_DIR:-}" ]]; then
  CMAKE_ARGS+=("-DQt6_DIR=$Qt6_DIR")
fi
cmake -S "$ROOT" -B "$BUILD_DIR" "${CMAKE_ARGS[@]}"

cmake --build "$BUILD_DIR" --config Release --parallel 2

APP_PATH="$BUILD_DIR/ECLiveStudio.app"
[[ -d "$APP_PATH" ]] || fail "CMake terminó, pero no se encontró el bundle esperado: $APP_PATH"

info "Bundle compilado: $APP_PATH"
info "Nota: esto no empaqueta automáticamente plugins/datos de OBS ni crea un DMG."
