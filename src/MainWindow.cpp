#include "MainWindow.h"
#include <QLabel>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), engine_(std::make_unique<ObsEngine>()) {
    setWindowTitle("EC Live Studio");
    setMinimumSize(1000, 680);
    resize(1280, 800);
    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(16, 14, 16, 14);
    root->setSpacing(12);
    auto *header = new QHBoxLayout;
    auto *brand = new QLabel("EC LIVE STUDIO");
    brand->setObjectName("brand");
    auto *profile = new QComboBox;
    profile->addItems({"Bajo consumo · 720p30", "Equilibrado · 1080p30"});
    header->addWidget(brand); header->addStretch();
    header->addWidget(new QLabel("Perfil")); header->addWidget(profile);
    root->addLayout(header);
    auto *work = new QHBoxLayout;
    auto *preview = new QLabel("VISTA PREVIA\n\nEl lienzo de libOBS se integrará en esta área");
    preview->setObjectName("preview"); preview->setAlignment(Qt::AlignCenter);
    preview->setMinimumSize(620, 390); work->addWidget(preview, 3);
    auto *side = new QVBoxLayout;
    auto *pt = new QLabel("PLATAFORMAS"); pt->setObjectName("section"); side->addWidget(pt);
    side->addWidget(new QLabel("Twitch · RTMP"));
    side->addWidget(new QLabel("TikTok LIVE · RTMP sujeto a permisos"));
    side->addWidget(new QLabel("YouTube · RTMP"));
    side->addWidget(new QLabel("Servidor RTMP personalizado"));
    auto *st = new QLabel("ESCENAS"); st->setObjectName("section");
    side->addSpacing(16); side->addWidget(st);
    side->addWidget(new QLabel("Escena principal"));
    side->addWidget(new QLabel("Cámara")); side->addWidget(new QLabel("Pausa"));
    side->addStretch(); work->addLayout(side, 1); root->addLayout(work, 4);
    auto *panels = new QHBoxLayout;
    auto *sources = new QLabel("FUENTES\n\nCámara · Captura · Ventana\nImagen · Video · Texto");
    sources->setObjectName("panel");
    auto *mixer = new QLabel("MEZCLADOR DE AUDIO\n\nMicrófono       ━━━━━━━━━\nAudio escritorio ━━━━━━━");
    mixer->setObjectName("panel");
    panels->addWidget(sources, 1); panels->addWidget(mixer, 2); root->addLayout(panels, 1);
    auto *controls = new QHBoxLayout;
    status_ = new QLabel("Motor libOBS sin iniciar");
    engineButton_ = new QPushButton("Inicializar motor");
    connect(engineButton_, &QPushButton::clicked, this, &MainWindow::initializeEngine);
    controls->addWidget(status_); controls->addStretch();
    controls->addWidget(new QPushButton("Grabar"));
    controls->addWidget(new QPushButton("Transmitir"));
    controls->addWidget(engineButton_); root->addLayout(controls);
    log_ = new QPlainTextEdit; log_->setReadOnly(true); log_->setMaximumHeight(72);
    log_->appendPlainText("Prototipo de interfaz. Los paneles aún no controlan libOBS.");
    root->addWidget(log_); setCentralWidget(central);
    setStyleSheet(R"(
      QMainWindow, QWidget { background:#17191f; color:#e8eaf0; font-family:Arial; font-size:13px; }
      QLabel#brand { font-size:19px; font-weight:800; letter-spacing:1px; color:#fff; }
      QLabel#section { color:#a88aff; font-weight:700; padding-top:7px; }
      QLabel#preview { background:#090b10; border:1px solid #343946; border-radius:9px; color:#9299a8; }
      QLabel#panel { background:#20242d; border:1px solid #343946; border-radius:8px; padding:14px; }
      QPushButton { background:#7655d6; color:white; border:0; border-radius:6px; padding:9px 15px; font-weight:600; }
      QPushButton:hover { background:#896de4; }
      QComboBox { background:#252a34; border:1px solid #414858; border-radius:5px; padding:7px; }
      QPlainTextEdit { background:#101319; border:1px solid #303744; border-radius:6px; color:#adb5c3; }
    )");
}
void MainWindow::initializeEngine() {
    QString error;
    if (engine_->initialize(&error)) {
        status_->setText("libOBS inicializado");
        log_->appendPlainText("Motor libOBS inicializado.");
        engineButton_->setEnabled(false); engineButton_->setText("Motor activo");
    } else {
        status_->setText("Error al iniciar libOBS"); log_->appendPlainText(error);
    }
}
