#pragma once

#include <QString>
#include <QWidget>
#include <obs.h>

class ObsEngine {
public:
    ObsEngine() = default;
    ~ObsEngine();

    bool initialize(QString *error = nullptr);
    bool attachPreview(QWidget *nativeWidget, QString *error = nullptr);
    void resizePreview(int width, int height);
    bool addCameraSource(QString *error = nullptr);
    bool addDisplayCaptureSource(QString *error = nullptr);
    void shutdown();

    bool isInitialized() const noexcept { return initialized_; }
    bool hasPreview() const noexcept { return display_ != nullptr; }

private:
    static void drawPreview(void *param, uint32_t width, uint32_t height);
    bool addInputSource(const char *typeId, const char *sourceName, QString *error);

    bool initialized_ = false;
    obs_scene_t *scene_ = nullptr;
    obs_source_t *sceneSource_ = nullptr;
    obs_display_t *display_ = nullptr;
    QWidget *previewWidget_ = nullptr;
};
