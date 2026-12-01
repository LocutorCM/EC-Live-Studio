#include "ObsEngine.h"
#include <obs.h>
ObsEngine::~ObsEngine() { shutdown(); }
bool ObsEngine::initialize(QString *error) {
    if (initialized_) return true;
    // La app empaquetada debe configurar locale, plugins, datos y config antes del startup.
    if (!obs_startup("es-MX", nullptr, nullptr)) {
        if (error) *error = "No se pudo iniciar libOBS.";
        return false;
    }
    initialized_ = true;
    return true;
}
void ObsEngine::shutdown() {
    if (!initialized_) return;
    obs_shutdown();
    initialized_ = false;
}
