#include "ObsEngine.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QWidget>
#include <QStandardPaths>

#include <cstdint>

ObsEngine::~ObsEngine() { shutdown(); }

bool ObsEngine::initialize(QString *error)
{
    if (initialized_)
        return true;

    const QString resources = QDir(QCoreApplication::applicationDirPath())
                                  .absoluteFilePath("../Resources");
    const QString frameworksPath = QDir(resources).absoluteFilePath("../Frameworks");
    const QString pluginsPath = QDir(resources).absoluteFilePath("../PlugIns");
    const QString libobsDataPath = QDir(resources).absoluteFilePath("data/libobs");
    const QString configPath = QDir(QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation))
                                   .absoluteFilePath("obs-module-config");

    if (!QDir(pluginsPath).exists() || !QDir(frameworksPath).exists()) {
        if (error) *error = "Faltan los directorios PlugIns o Frameworks de libOBS dentro del bundle.";
        return false;
    }
    if (!QDir(libobsDataPath).exists()) {
        if (error) *error = "No se encontraron los datos de libOBS: " + libobsDataPath;
        return false;
    }

    QDir().mkpath(configPath);
    obs_add_data_path(libobsDataPath.toUtf8().constData());

    if (!obs_startup("es-MX", configPath.toUtf8().constData(), nullptr)) {
        if (error) *error = "libOBS no pudo inicializarse.";
        return false;
    }

    // En macOS los módulos oficiales se distribuyen como bundles .plugin.
    // El backend OpenGL vive junto a libobs en Frameworks.
    obs_add_module_path(frameworksPath.toUtf8().constData(),
                        libobsDataPath.toUtf8().constData());

    const auto loadPluginBundle = [&](const QString &bundleName,
                                      const QString &binaryName) -> bool {
        const QString bundle = QDir(pluginsPath).absoluteFilePath(
            bundleName + ".plugin/Contents");
        QString binary = QDir(bundle).absoluteFilePath("MacOS/" + binaryName);
        if (!QFileInfo::exists(binary)) {
            const QString withSo = binary + ".so";
            const QString withDylib = binary + ".dylib";
            if (QFileInfo::exists(withSo))
                binary = withSo;
            else if (QFileInfo::exists(withDylib))
                binary = withDylib;
        }
        const QString data = QDir(bundle).absoluteFilePath("Resources");
        if (!QFileInfo::exists(binary))
            return false;
        obs_module_t *module = nullptr;
        if (obs_open_module(&module, binary.toUtf8().constData(),
                            data.toUtf8().constData()) != MODULE_SUCCESS)
            return false;
        return module && obs_init_module(module);
    };

    if (!loadPluginBundle("mac-avcapture", "mac-avcapture")) {
        if (error) *error = "No se pudo cargar mac-avcapture.plugin. Revisa que el bundle incluya el módulo Intel y sus dependencias.";
        obs_shutdown();
        return false;
    }
    if (!loadPluginBundle("mac-capture", "mac-capture")) {
        if (error) *error = "No se pudo cargar mac-capture.plugin para capturar pantalla.";
        obs_shutdown();
        return false;
    }
    obs_post_load_modules();

    struct obs_video_info video = {};
    video.graphics_module = "libobs-opengl";
    video.fps_num = 30;
    video.fps_den = 1;
    video.base_width = 1280;
    video.base_height = 720;
    video.output_width = 1280;
    video.output_height = 720;
    video.output_format = VIDEO_FORMAT_NV12;
    video.gpu_conversion = true;
    video.colorspace = VIDEO_CS_709;
    video.range = VIDEO_RANGE_PARTIAL;
    video.scale_type = OBS_SCALE_BICUBIC;

    const int videoResult = obs_reset_video(&video);
    if (videoResult != OBS_VIDEO_SUCCESS) {
        if (error) *error = QString("No se pudo iniciar el video de libOBS (código %1).")
                                .arg(videoResult);
        obs_shutdown();
        return false;
    }

    struct obs_audio_info audio = {};
    audio.samples_per_sec = 48000;
    audio.speakers = SPEAKERS_STEREO;
    if (!obs_reset_audio(&audio)) {
        if (error) *error = "No se pudo iniciar el audio de libOBS.";
        obs_shutdown();
        return false;
    }

    scene_ = obs_scene_create("Escena principal");
    if (!scene_) {
        if (error) *error = "No se pudo crear la escena principal.";
        obs_shutdown();
        return false;
    }
    sceneSource_ = obs_scene_get_source(scene_);
    obs_set_output_source(0, sceneSource_);

    initialized_ = true;
    return true;
}

bool ObsEngine::attachPreview(QWidget *nativeWidget, QString *error)
{
    if (!initialized_) {
        if (error) *error = "Primero inicializa el motor libOBS.";
        return false;
    }
    if (!nativeWidget) {
        if (error) *error = "No se recibió el área de vista previa.";
        return false;
    }
    if (display_) {
        obs_display_remove_draw_callback(display_, &ObsEngine::drawPreview, this);
        obs_display_destroy(display_);
        display_ = nullptr;
    }

    nativeWidget->setAttribute(Qt::WA_NativeWindow, true);
    const WId nativeId = nativeWidget->winId();
    struct gs_init_data init = {};
    init.window.view = reinterpret_cast<id>(static_cast<uintptr_t>(nativeId));
    const qreal scale = nativeWidget->devicePixelRatioF();
    init.cx = static_cast<uint32_t>(qMax(1, qRound(nativeWidget->width() * scale)));
    init.cy = static_cast<uint32_t>(qMax(1, qRound(nativeWidget->height() * scale)));
    init.num_backbuffers = 2;
    init.format = GS_BGRA;
    init.zsformat = GS_ZS_NONE;

    display_ = obs_display_create(&init, 0xFF090B10);
    if (!display_) {
        if (error) *error = "libOBS no pudo crear la superficie de vista previa.";
        return false;
    }
    previewWidget_ = nativeWidget;
    obs_display_add_draw_callback(display_, &ObsEngine::drawPreview, this);
    return true;
}

void ObsEngine::resizePreview(int width, int height)
{
    if (display_ && width > 0 && height > 0)
        obs_display_resize(display_, static_cast<uint32_t>(width), static_cast<uint32_t>(height));
}


void ObsEngine::drawPreview(void *, uint32_t, uint32_t)
{
    gs_reset_viewport();
    struct vec4 clearColor;
    vec4_set(&clearColor, 0.035f, 0.043f, 0.063f, 1.0f);
    gs_clear(GS_CLEAR_COLOR, &clearColor, 0.0f, 0);
    obs_render_main_texture();
}

bool ObsEngine::addInputSource(const char *typeId, const char *sourceName, QString *error)
{
    if (!initialized_ || !scene_) {
        if (error) *error = "El motor o la escena no están inicializados.";
        return false;
    }
    if (!obs_source_get_display_name(typeId)) {
        if (error) *error = QString("No está disponible el módulo de captura '%1'.")
                                .arg(QString::fromUtf8(typeId));
        return false;
    }

    obs_data_t *settings = obs_get_source_defaults(typeId);
    obs_source_t *source = obs_source_create(typeId, sourceName, settings, nullptr);
    if (settings)
        obs_data_release(settings);
    if (!source) {
        if (error) *error = QString("No se pudo crear la fuente '%1'.")
                                .arg(QString::fromUtf8(sourceName));
        return false;
    }

    obs_sceneitem_t *item = obs_scene_add(scene_, source);
    obs_source_release(source);
    if (!item) {
        if (error) *error = "No se pudo agregar la fuente a la escena.";
        return false;
    }
    return true;
}

bool ObsEngine::addCameraSource(QString *error)
{
    return addInputSource("macos-avcapture", "Cámara", error);
}

bool ObsEngine::addDisplayCaptureSource(QString *error)
{
    return addInputSource("display_capture", "Captura de pantalla", error);
}

void ObsEngine::shutdown()
{
    if (display_) {
        obs_display_remove_draw_callback(display_, &ObsEngine::drawPreview, this);
        obs_display_destroy(display_);
        display_ = nullptr;
    }
    previewWidget_ = nullptr;

    if (sceneSource_) {
        obs_set_output_source(0, nullptr);
        sceneSource_ = nullptr; // La escena conserva la propiedad de su source.
    }
    if (scene_) {
        obs_scene_release(scene_);
        scene_ = nullptr;
    }
    if (initialized_) {
        obs_shutdown();
        initialized_ = false;
    }
}
