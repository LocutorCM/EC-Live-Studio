#pragma once
#include <QMainWindow>
#include <memory>
#include "ObsEngine.h"
class QLabel;
class QPushButton;
class QPlainTextEdit;
class MainWindow final : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private slots:
    void initializeEngine();
private:
    std::unique_ptr<ObsEngine> engine_;
    QLabel *status_;
    QPlainTextEdit *log_;
    QPushButton *engineButton_;
};
