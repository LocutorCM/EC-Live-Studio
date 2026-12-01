# Roadmap y criterios de aceptación

## Base
- [x] Nombre, estructura y primera interfaz.
- [x] Ciclo de vida básico de libOBS.
- [ ] Validar compilación en Mac Intel con Monterey.
- [ ] Empaquetar correctamente datos, locales y plugins de libOBS.

## Motor de estudio
- [ ] Preview/render de libOBS.
- [ ] Crear, renombrar, duplicar y guardar escenas.
- [ ] Fuentes de cámara, captura de pantalla/ventana, imagen, medios y texto.
- [ ] Transformaciones, recorte, orden, visibilidad, propiedades y filtros.
- [ ] Transiciones y modo estudio.

## Audio y grabación
- [ ] Selección de dispositivos, monitorización y medidores.
- [ ] Mezclador con volumen, mute y filtros.
- [ ] Grabación local y configuración de formato.

## Plataformas
- [ ] RTMP personalizado y reconexión.
- [ ] Twitch OAuth y metadatos del canal.
- [ ] YouTube Live.
- [ ] TikTok LIVE RTMP condicionado a permisos de la cuenta.
- [ ] Estado, bitrate, FPS y estadísticas por destino.
- [ ] Multistream con salida codificada compartida cuando sea compatible.

## Rendimiento y distribución
- [ ] Perfil inicial 720p30.
- [ ] Aceleración de hardware cuando esté disponible.
- [ ] Limitar FPS de preview y procesos en segundo plano.
- [ ] Pruebas de CPU, RAM, frames perdidos y estabilidad.
- [ ] Firma, notarización y DMG para macOS 12 Intel.

No se marca una función como terminada hasta que el control de interfaz ejecute una operación real del motor y pase pruebas en Monterey Intel.
