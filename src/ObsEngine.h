#pragma once
#include <QString>
class ObsEngine {
public:
    ObsEngine() = default;
    ~ObsEngine();
    bool initialize(QString *error = nullptr);
    void shutdown();
    bool isInitialized() const noexcept { return initialized_; }
private:
    bool initialized_ = false;
};
