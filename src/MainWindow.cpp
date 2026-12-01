#include "MainWindow.h"
#include "ObsEngine.h"

#include <QLabel>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QWidget>
#include <QResizeEvent>
#include <QShowEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), engine_(std::make_unique<ObsEngine>())
{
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
    header->addWidget(brand);
    header->addStretch();
    header->addWidget(new QLabel("Perfil"));
    header->addWidget(profile);
    root->addLayout(header);

    auto *work = new QHBoxLayout;
    preview_ = new QWidget;
    preview_->setObjectName("preview");
    preview_->setMinimumSize(620, 390);
    preview_->setAttribute(Qt::WA_NativeWindow, true);
    work->addWidget(preview_, 3);

    auto *side = new QVBoxLayout;
    auto *pt = new QLabel("PLATAFORMAS");
    pt->setObjectName("section");
    side->addWidget(pt);
    side->addWidget(new QLabel("Twitch · RTMP (pendiente)"));
    side->addWidget(new QLabel("TikTok LIVE · sujeto a permisos"));
    side->addWidget(new QLabel("YouTube · RTMP (pendiente)"));
    side->addWidget(new QLabel("Servidor RTMP personalizado"));
    auto *st = new QLabel("ESCENAS");
    st->setObjectName("section");
    side->addSpacing(16);
    side->addWidget(st);
    side->addWidget(new QLabel("Escena principal"));
    side->addStretch();
    work->addLayout(side, 1);
    root->addLayout(work, 4);

    auto *panels = new QHBoxLayout;
    auto *sourcesPanel = new QWidget;
    sourcesPanel->setObjectName("panel");
    auto *sourcesLayout = new QVBoxLayout(sourcesPanel);
    auto *sourcesTitle = new QLabel("FUENTES");
    sourcesTitle->setObjectName("section");
    sourcesLayout->addWidget(sourcesTitle);
    cameraButton_ = new QPushButton("＋ Agregar cámara");
    screenButton_ = new QPushButton("＋ Capturar pantalla");
    cameraButton_->setEnabled(false);
    screenButton_->setEnabled(false);
    connect(cameraButton_, &QPushButton::clicked, this, &MainWindow::addCamera);
    connect(screenButton_, &QPushButton::clicked, this, &MainWindow::addDisplayCapture);
    sourcesLayout->addWidget(cameraButton_);
    sourcesLayout->addWidget(screenButton_);
    sourcesLayout->addStretch();

    auto *mixer = new QLabel("MEZCLADOR DE AUDIO\n\nMicrófono       ━━━━━━━━━\nAudio escritorio ━━━━━━━\n\nControl de audio: siguiente fase");
    mixer->setObjectName("panel");
    panels->addWidget(sourcesPanel, 1);
    panels->addWidget(mixer, 2);
    root->addLayout(panels, 1);

    auto *controls = new QHBoxLayout;
    status_ = new QLabel("Motor libOBS sin iniciar");
    engineButton_ = new QPushButton("Inicializar motor");
    connect(engineButton_, &QPushButton::clicked, this, &MainWindow::initializeEngine);
    controls->addWidget(status_);
    controls->addStretch();
    controls->addWidget(new QPushButton("Grabar · pendiente"));
    controls->addWidget(new QPushButton("Transmitir · pendiente"));
    controls->addWidget(engineButton_);
    root->addLayout(controls);

    log_ = new QPlainTextEdit;
    log_->setReadOnly(true);
    log_->setMaximumHeight(72);
    log_->appendPlainText("EC Live Studio · integración inicial de libOBS. Las capturas requieren permisos de macOS.");
    root->addWidget(log_);
    setCentralWidget(central);

    setStyleSheet(R"(
      QMainWindow, QWidget { background:#17191f; color:#e8eaf0; font-family:Arial; font-size:13px; }
      QLabel#brand { font-size:19px; font-weight:800; letter-spacing:1px; color:#fff; }
      QLabel#section { color:#a88aff; font-weight:700; padding-top:5px; }
      QWidget#preview { background:#090b10; border:1px solid #343946; border-radius:9px; }
      QWidget#panel, QLabel#panel { background:#20242d; border:1px solid #343946; border-radius:8px; padding:12px; }
      QPushButton { background:#7655d6; color:white; border:0; border-radius:6px; padding:9px 12px; font-weight:600; }
      QPushButton:hover { background:#896de4; }
      QPushButton:disabled { background:#3a3d46; color:#858b98; }
      QComboBox { background:#252a34; border:1px solid #414858; border-radius:5px; padding:7px; }
      QPlainTextEdit { background:#101319; border:1px solid #303744; border-radius:6px; color:#adb5c3; }
    )");
}

MainWindow::~MainWindow() = default;

void MainWindow::initializeEngine()
{
    QString error;
    if (!engine_->initialize(&error)) {
        status_->setText("Error al iniciar libOBS");
        log_->appendPlainText(error);
        return;
    }

    if (!engine_->attachPreview(preview_, &error)) {
        status_->setText("Motor activo · vista previa no disponible");
        log_->appendPlainText(error);
    } else {
        status_->setText("libOBS activo · vista previa conectada");
        log_->appendPlainText("Motor OBS iniciado. Lienzo 1280×720 a 30 FPS.");
    }

    cameraButton_->setEnabled(true);
    screenButton_->setEnabled(true);
    engineButton_->setEnabled(false);
    engineButton_->setText("Motor activo");
}

void MainWindow::addCamera()
{
    QString error;
    if (engine_->addCameraSource(&error))
        log_->appendPlainText("Fuente de cámara agregada a la escena.");
    else
        log_->appendPlainText(error);
}

void MainWindow::addDisplayCapture()
{
    QString error;
    if (engine_->addDisplayCaptureSource(&error))
        log_->appendPlainText("Fuente de captura de pantalla agregada. macOS puede solicitar permiso de Grabación de pantalla.");
    else
        log_->appendPlainText(error);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (engine_ && engine_->hasPreview() && preview_) {
        const qreal scale = preview_->devicePixelRatioF();
        engine_->resizePreview(qMax(1, qRound(preview_->width() * scale)),
                               qMax(1, qRound(preview_->height() * scale)));
    }
}
