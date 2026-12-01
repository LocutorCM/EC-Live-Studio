#!/usr/bin/env bash
set -euo pipefail

OBS_APP="${OBS_APP:-/Applications/OBS.app}"
APP_PATH="${1:-}"

fail() { printf 'ERROR: %s\n' "$*" >&2; exit 2; }

[[ -n "$APP_PATH" ]] || fail "Uso: OBS_APP=/Applications/OBS.app bash scripts/import-obs-runtime.sh /ruta/EC Live Studio.app"
[[ -d "$OBS_APP/Contents" ]] || fail "No se encontró OBS.app en: $OBS_APP"
[[ -d "$APP_PATH/Contents" ]] || fail "No se encontró el bundle de EC Live Studio: $APP_PATH"

OBS_VERSION=$(/usr/libexec/PlistBuddy -c 'Print :CFBundleShortVersionString' "$OBS_APP/Contents/Info.plist" 2>/dev/null || true)
[[ "$OBS_VERSION" == "32.1.2" ]] || fail "Se requiere exactamente OBS 32.1.2 para Monterey. Versión detectada: ${OBS_VERSION:-desconocida}"

FRAMEWORKS="$OBS_APP/Contents/Frameworks"
PLUGINS="$OBS_APP/Contents/PlugIns"
DATA="$OBS_APP/Contents/Resources/data"

[[ -d "$FRAMEWORKS/libobs.framework" ]] || fail "OBS.app no contiene libobs.framework."
[[ -d "$PLUGINS/mac-avcapture.plugin" ]] || fail "Falta mac-avcapture.plugin."
[[ -d "$PLUGINS/mac-capture.plugin" ]] || fail "Falta mac-capture.plugin."
[[ -d "$DATA/libobs" ]] || fail "Faltan los datos de libOBS."

LIBOBS_BINARY="$FRAMEWORKS/libobs.framework/Versions/Current/libobs"
OBS_ARCHS="$(lipo -archs "$LIBOBS_BINARY" 2>/dev/null || true)"
case " $OBS_ARCHS " in
  *" x86_64 "*) ;;
  *) fail "La biblioteca libOBS no contiene arquitectura Intel x86_64 (detectado: ${OBS_ARCHS:-desconocida})." ;;
esac

mkdir -p "$APP_PATH/Contents/Frameworks" "$APP_PATH/Contents/PlugIns" "$APP_PATH/Contents/Resources"
rsync -a "$FRAMEWORKS/" "$APP_PATH/Contents/Frameworks/"
rsync -a "$PLUGINS/" "$APP_PATH/Contents/PlugIns/"
mkdir -p "$APP_PATH/Contents/Resources/data"
rsync -a "$DATA/" "$APP_PATH/Contents/Resources/data/"

cat > "$APP_PATH/Contents/Resources/qt.conf" <<'QTCONF'
[Paths]
Prefix = ..
Plugins = PlugIns
QTCONF

printf '\nRuntime OBS %s importado en:\n%s\n' "$OBS_VERSION" "$APP_PATH"
printf 'Siguiente paso: compilar con la misma versión principal de Qt usada por OBS 32.1.2 y validar permisos/captura en Monterey.\n'
