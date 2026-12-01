# EC Live Studio

Aplicación de escritorio de streaming para Mac Intel, con interfaz propia basada en Qt y motor multimedia libOBS.

> **Estado actual: prototipo técnico.** Este repositorio contiene una ventana inicial y una base de compilación. Todavía no es un OBS alternativo funcional, no permite emitir ni grabar y no genera un DMG listo para instalar. No se debe presentar como terminado.

## Objetivo de plataforma

- Objetivo de despliegue: macOS 12 Monterey (Intel x86_64).
- Interfaz propia, ligera, con Qt 6.
- Motor multimedia: libOBS, sin reimplementar captura ni codificación.
- Plataformas previstas: Twitch, TikTok LIVE (si TikTok habilita RTMP para la cuenta), YouTube y RTMP personalizado.
- Perfil conservador inicial previsto: 720p30.
- Credenciales protegidas mediante macOS Keychain en la versión funcional.

## Estado de funciones

| Área | Estado |
|---|---|
| Ventana inicial Qt | Prototipo |
| Detección/enlace de libOBS | Base CMake; falta validar en Mac |
| Inicio de libOBS | Implementación inicial, aún sin validar |
| Vista previa real | Pendiente |
| Escenas y fuentes reales | Pendiente |
| Mezclador y dispositivos de audio | Pendiente |
| Grabación | Pendiente |
| Twitch / TikTok / YouTube / RTMP | Pendiente |
| Multistream | Pendiente |
| Empaquetado de plugins y datos OBS | Pendiente |
| DMG firmado y probado | Pendiente |

Los botones de grabar y transmitir que aparecen en la ventana actual son todavía elementos de interfaz y **no inician una emisión**.

## Compatibilidad de libOBS

La versión del motor OBS debe elegirse con cuidado. La guía actual de compilación de OBS para macOS indica macOS 13.5 como mínimo, por lo que esa rama actual no sirve como base directa para garantizar compatibilidad con Monterey 12. Para este proyecto hay que fijar una versión anterior de OBS/libOBS que todavía sea compatible con macOS 12 y probarla en un Mac Intel real.

No basta con enlazar la biblioteca: la aplicación final también debe incluir las bibliotecas auxiliares, módulos/plugins y datos de OBS en la estructura correcta. El prototipo actual todavía no hace ese empaquetado.

## Requisitos de desarrollo

- Mac Intel x86_64 con macOS 12 o posterior.
- Xcode Command Line Tools.
- CMake 3.24 o posterior.
- Qt 6 compatible con macOS 12.
- libOBS de una versión compatible con Monterey, con encabezados y biblioteca.
- Plugins y datos de OBS de la misma compilación de libOBS.

## Compilar la base actual

Configura las rutas a Qt 6 y libOBS:

```bash
export Qt6_DIR="/ruta/a/Qt/6.x/macos/lib/cmake/Qt6"
export LIBOBS_ROOT="/ruta/a/libobs.framework"
bash scripts/build-macos.sh
```

`LIBOBS_ROOT` también puede apuntar a un prefijo de desarrollo que contenga los encabezados `obs.h` y la biblioteca. El script comprueba que se ejecute en macOS Intel y fija el destino mínimo en macOS 12.0.

Una compilación exitosa de esta base **no significa** que la aplicación ya tenga plugins/datos de OBS empaquetados ni que esté lista para distribuir.

## Seguridad

- Nunca subir claves RTMP, tokens OAuth, secretos ni archivos de credenciales al repositorio.
- La versión final debe guardar tokens en macOS Keychain.
- TikTok no garantiza acceso RTMP a todas las cuentas; depende de los permisos que TikTok conceda.

## Rendimiento

El perfil inicial previsto es 720p30 para reducir carga. El rendimiento real depende del modelo exacto de CPU/GPU, memoria, encoder, cámara, escenas y conexión. No se promete ausencia total de frames perdidos en todos los Mac Intel.

## Próximas fases

1. Fijar una versión de libOBS compatible con Monterey y validar el arranque en Mac Intel.
2. Empaquetar correctamente frameworks, módulos/plugins y datos.
3. Integrar una vista previa real, escenas y fuentes de captura.
4. Implementar audio, grabación y salidas RTMP.
5. Añadir autenticación de plataformas y multistream donde esté permitido.
6. Compilar, probar, firmar y generar un DMG en hardware compatible.
