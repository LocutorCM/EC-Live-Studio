#!/usr/bin/env bash
set -euo pipefail

OBS_APP="${OBS_APP:-/Applications/OBS.app}"
OBS_SOURCE_DIR="${OBS_SOURCE_DIR:-}"
APP_PATH="${1:-}"

fail() { printf 'ERROR: %s\n' "$*" >&2; exit 2; }
info() { printf '==> %s\n' "$*"; }

[[ -n "$APP_PATH" ]] || fail "Uso: OBS_APP=/Applications/OBS.app bash scripts/import-obs-runtime.sh /ruta/EC Live Studio.app"
[[ -d "$OBS_APP/Contents" ]] || fail "No se encontró OBS.app en: $OBS_APP"
[[ -d "$APP_PATH/Contents" ]] || fail "No se encontró el bundle de EC Live Studio: $APP_PATH"

OBS_VERSION=$(/usr/libexec/PlistBuddy -c 'Print :CFBundleShortVersionString' "$OBS_APP/Contents/Info.plist" 2>/dev/null || true)
[[ "$OBS_VERSION" == "32.1.2" ]] || fail "Se requiere exactamente OBS 32.1.2 para Monterey. Versión detectada: ${OBS_VERSION:-desconocida}"

FRAMEWORKS="$OBS_APP/Contents/Frameworks"
PLUGINS="$OBS_APP/Contents/PlugIns"
RESOURCES="$OBS_APP/Contents/Resources"
DATA="$RESOURCES/data"
DATA_LIBOBS="$DATA/libobs"

[[ -d "$FRAMEWORKS/libobs.framework" ]] || fail "OBS.app no contiene libobs.framework."
[[ -d "$PLUGINS/mac-avcapture.plugin" ]] || fail "Falta mac-avcapture.plugin."
[[ -d "$PLUGINS/mac-capture.plugin" ]] || fail "Falta mac-capture.plugin."

# Algunas distribuciones de OBS no incluyen libobs/data dentro del bundle
# de la aplicación. Recuperar los shaders/efectos del mismo tag 32.1.2.
if [[ ! -d "$DATA_LIBOBS" ]]; then
  SOURCE_LIBOBS_DATA="$OBS_SOURCE_DIR/libobs/data"
  if [[ -n "$OBS_SOURCE_DIR" && -d "$SOURCE_LIBOBS_DATA" ]]; then
    info "El runtime no trae Resources/data/libobs; usando datos oficiales de OBS 32.1.2 desde: $SOURCE_LIBOBS_DATA"
    mkdir -p "$DATA_LIBOBS"
    rsync -a "$SOURCE_LIBOBS_DATA/" "$DATA_LIBOBS/"
  else
    info "No se encontró data/libobs en el bundle. Contenido de Resources:"
    find "$RESOURCES" -maxdepth 4 -print 2>/dev/null | head -200 || true
    fail "Faltan los datos de libOBS y no está disponible OBS_SOURCE_DIR/libobs/data."
  fi
fi

[[ -f "$DATA_LIBOBS/default.effect" ]] || fail "Los datos de libOBS están incompletos: falta default.effect en $DATA_LIBOBS."

LIBOBS_BINARY="$FRAMEWORKS/libobs.framework/Versions/Current/libobs"
[[ -f "$LIBOBS_BINARY" ]] || fail "No se encontró el binario de libobs.framework."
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

# Revalidar la estructura final, no solo la carpeta de origen.
[[ -f "$APP_PATH/Contents/Resources/data/libobs/default.effect" ]] || fail "No se copiaron correctamente los datos de libOBS al bundle final."

cat > "$APP_PATH/Contents/Resources/qt.conf" <<'QTCONF'
[Paths]
Prefix = ..
Plugins = PlugIns
QTCONF

printf '\nRuntime OBS %s importado en:\n%s\n' "$OBS_VERSION" "$APP_PATH"
printf 'Datos libOBS: %s\n' "$APP_PATH/Contents/Resources/data/libobs"
printf 'Siguiente paso: macdeployqt y validación de dependencias/plugins en Monterey.\n'
