# EC Live Studio

Aplicación de escritorio de streaming para macOS Monterey 12 en Macs Intel (x86_64), con interfaz propia basada en Qt y motor multimedia libOBS.

> **Estado:** inicio del proyecto. Este repositorio contiene la base de arquitectura y una primera ventana de aplicación. Aún no es una alternativa completa a OBS ni genera un instalador DMG. La captura, preview, escenas, mezcla, grabación y emisión deben integrarse y probarse por etapas en un Mac Intel con Monterey.

## Objetivos
- Compatible con macOS 12 Monterey e Intel x86_64.
- Interfaz nativa ligera; cargar sólo los módulos necesarios.
- Motor libOBS para escenas, fuentes, filtros, renderizado y codificación.
- Twitch, TikTok LIVE (si la cuenta tiene habilitado LIVE/RTMP), YouTube y RTMP personalizado.
- Grabación local y multistream cuando los destinos permitan compartir una salida codificada.
- Perfil inicial de bajo consumo: 720p30.

## Estructura
- `src/`: aplicación Qt y ciclo de vida del motor libOBS.
- `docs/ROADMAP.md`: fases y criterios de aceptación.
- `scripts/build-macos.sh`: compilación local contra dependencias instaladas.

## Requisitos de desarrollo
- Mac Intel con macOS 12.
- Xcode Command Line Tools.
- CMake 3.24+, Ninja y Qt 6 compatible con macOS 12.
- Una compilación de libOBS compatible con Monterey, incluyendo plugins y datos de OBS.
- Para distribuir: empaquetado de frameworks/plugins, firma, notarización y DMG.

La base no descarga ni incorpora automáticamente libOBS. Configura `LIBOBS_ROOT` a una instalación compatible.

## Compilar
```bash
export Qt6_DIR="/ruta/a/Qt/6.x/macos/lib/cmake/Qt6"
export LIBOBS_ROOT="/ruta/a/libobs"
./scripts/build-macos.sh
```

## Privacidad y credenciales
Las claves RTMP y tokens OAuth nunca deben guardarse en el repositorio ni en archivos de configuración en texto plano. La integración final debe utilizar macOS Keychain.

## Límites de plataforma
- TikTok no garantiza acceso RTMP a todas las cuentas; depende de los permisos habilitados por TikTok.
- El rendimiento depende del modelo exacto de CPU/GPU, RAM, cámara, resolución y encoder disponible. 720p30 será el perfil conservador inicial; no se promete emisión sin pérdida de frames en todo Mac Intel.
- El proyecto debe compilarse y probarse en hardware real con macOS Monterey antes de declarar compatibilidad.
