# EC Live Studio

Aplicación de escritorio de streaming para Mac Intel con macOS Monterey 12, interfaz propia en Qt y motor multimedia libOBS.

> **Estado: integración inicial en desarrollo.** Ya existe código para iniciar libOBS, cargar los módulos macOS de cámara y captura de pantalla, crear una escena 720p30 y dibujar la textura principal en una superficie nativa Qt. Todavía no se ha compilado ni validado en un Mac real. No hay DMG ni se debe considerar funcional hasta completar esa prueba.

## Versión de OBS fijada

La base de compatibilidad es **OBS Studio 32.1.2 Intel (x86_64)**. OBS confirma que 32.1.2 es la última versión compatible con macOS 12; OBS 32.2.x no inicia en Monterey debido a un cambio de Qt. No actualizar libOBS por separado: los módulos deben proceder de la misma compilación.

## Funciones implementadas en código

| Función | Estado |
|---|---|
| Inicio de libOBS | Código agregado; falta validar en Monterey |
| Carga de `mac-avcapture.plugin` | Código agregado; falta probar |
| Carga de `mac-capture.plugin` | Código agregado; falta probar |
| Escena principal 1280×720 / 30 FPS | Código agregado |
| Vista previa en widget Qt nativo | Código agregado; falta validar en GPU Intel |
| Botón Agregar cámara | Conectado a `macos-avcapture`; falta probar permisos y dispositivos |
| Botón Capturar pantalla | Conectado a `display_capture`; falta probar permisos |
| Mezclador, grabación y transmisión | Pendientes |
| DMG | Pendiente |

## Estructura esperada del bundle

El ejecutable necesita el runtime de la misma distribución OBS 32.1.2 Intel:

- `Contents/Frameworks/`: `libobs.framework`, backend OpenGL y dependencias.
- `Contents/PlugIns/`: bundles oficiales `.plugin`, incluidos `mac-avcapture.plugin` y `mac-capture.plugin`.
- `Contents/Resources/data/libobs/`: efectos y datos base.
- `Contents/Resources/data/obs-plugins/`: datos/locales de módulos.

No basta con copiar únicamente `libobs.framework`: las dependencias, módulos y archivos de datos deben conservar su estructura.

## Importar el runtime desde OBS 32.1.2

Instala la versión oficial Intel OBS 32.1.2 y compila primero la app. Después ejecuta:

```bash
OBS_APP="/Applications/OBS.app" \
bash scripts/import-obs-runtime.sh "build/ECLiveStudio.app"
```

El script verifica la versión 32.1.2, comprueba arquitectura x86_64 y copia frameworks, módulos y datos al bundle de EC Live Studio. No copia configuraciones personales ni credenciales.

## Requisitos para compilar

- Mac Intel x86_64 con macOS 12 Monterey.
- Xcode Command Line Tools.
- CMake 3.24+ y Qt 6 compatible con Monterey.
- Runtime oficial OBS 32.1.2 Intel importado al bundle.
- Qt de compilación compatible con la versión Qt usada por OBS 32.1.2.

Ejemplo de configuración:

```bash
export Qt6_DIR="/ruta/a/Qt6/lib/cmake/Qt6"
export LIBOBS_ROOT="/ruta/a/OBS.app/Contents/Frameworks"
bash scripts/build-macos.sh
```

## Permisos de macOS

El bundle incluye descripciones de uso de cámara y micrófono. macOS también requiere que el usuario autorice Cámara, Micrófono y Grabación de pantalla en Privacidad y seguridad. Después de conceder el permiso de pantalla puede ser necesario cerrar y volver a abrir la aplicación.

## Rendimiento

El perfil de arranque está limitado a 720p30 para reducir carga en Mac Intel. La capacidad real depende de CPU, GPU, memoria, cámara, escenas y encoder. No se promete ausencia de frames perdidos sin probar el equipo concreto.

## Pendiente antes de declarar funcional

1. Compilar contra el runtime importado y resolver cualquier incompatibilidad de Qt/ABI.
2. Ejecutar en Monterey Intel y verificar carga de módulos en el log de libOBS.
3. Confirmar preview estable y redimensionamiento del área.
4. Probar selección real de cámara y captura de pantalla con permisos.
5. Implementar propiedades de fuentes, lista de escenas y persistencia.
6. Añadir mezclador, grabación, encoder y RTMP.
7. Firmar, empaquetar y validar el DMG.

## Compilación automática de prueba

El repositorio incluye un workflow de GitHub Actions para compilar la versión Intel y producir un DMG de prueba. Se ejecuta al modificar el código de la app o desde **Actions → Build EC Live Studio (Intel) → Run workflow**. Usa un runner Intel macOS 15, Qt 6.8.3 y el runtime oficial OBS 32.1.2 Intel; el objetivo del bundle sigue siendo macOS 12. El DMG resultante es un artefacto de prueba sin notarización y debe validarse en el Mac Monterey real antes de considerarse listo.
