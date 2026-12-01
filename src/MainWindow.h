#pragma once
#include <QMainWindow>
#include <memory>


class ObsEngine;
class QLabel;
class QPushButton;
class QPlainTextEdit;
class QWidget;
class QResizeEvent;

class MainWindow final : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void initializeEngine();
    void addCamera();
    void addDisplayCapture();

private:
    std::unique_ptr<ObsEngine> engine_;
    QLabel *status_ = nullptr;
    QPlainTextEdit *log_ = nullptr;
    QPushButton *engineButton_ = nullptr;
    QWidget *preview_ = nullptr;
    QPushButton *cameraButton_ = nullptr;
    QPushButton *screenButton_ = nullptr;
};
