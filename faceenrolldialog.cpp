#include "faceenrolldialog.h"
#include "connexion.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include <QDir>

FaceEnrollDialog::FaceEnrollDialog(int fishermanId, QWidget *parent)
    : QDialog(parent)
    , m_fishermanId(fishermanId)
    , m_process(nullptr)
{
    setWindowTitle("Enregistrement du visage");
    setFixedSize(520, 480);
    setStyleSheet("background-color:#1A2332;");

    m_capturePath = QDir::tempPath() + "/face_enroll.jpg";
    m_scriptPath  = QApplication::applicationDirPath() + "/enroll.py";

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    layout->setContentsMargins(20, 20, 20, 20);

    auto *title = new QLabel("Enregistrement biométrique", this);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color:#4FC3F7; font-size:18px; font-weight:bold;");
    layout->addWidget(title);

    m_preview = new QLabel(this);
    m_preview->setFixedSize(480, 360);
    m_preview->setAlignment(Qt::AlignCenter);
    m_preview->setStyleSheet(
        "border:2px solid #2C5F8A; border-radius:6px; background:#060F18;");
    layout->addWidget(m_preview);

    m_status = new QLabel("Positionnez le visage puis cliquez Capturer.", this);
    m_status->setAlignment(Qt::AlignCenter);
    m_status->setWordWrap(true);
    m_status->setStyleSheet("color:#90CAF9; font-size:13px;");
    layout->addWidget(m_status);

    auto *btnRow = new QHBoxLayout;

    m_captureBtn = new QPushButton("  Capturer et enregistrer", this);
    m_captureBtn->setFixedHeight(44);
    m_captureBtn->setStyleSheet(
        "QPushButton { background:#1565C0; color:white; border:none;"
        "   border-radius:8px; font-size:14px; }"
        "QPushButton:hover { background:#1976D2; }");

    auto *cancelBtn = new QPushButton("Annuler", this);
    cancelBtn->setFixedHeight(44);
    cancelBtn->setStyleSheet(
        "QPushButton { background:#37474F; color:#90CAF9; border:none;"
        "   border-radius:8px; font-size:14px; }"
        "QPushButton:hover { background:#546E7A; }");

    btnRow->addWidget(m_captureBtn);
    btnRow->addWidget(cancelBtn);
    layout->addLayout(btnRow);

    connect(m_captureBtn, &QPushButton::clicked,
            this, &FaceEnrollDialog::onCaptureClicked);
    connect(cancelBtn, &QPushButton::clicked,
            this, &QDialog::reject);

    // Check Python script exists
    if (!QFile::exists(m_scriptPath)) {
        m_status->setText("ERREUR: enroll.py introuvable dans " + m_scriptPath);
        m_status->setStyleSheet("color:#EF9A9A; font-size:12px;");
        m_captureBtn->setEnabled(false);
    }

    m_cap.open(0);
    if (!m_cap.isOpened()) {
        m_status->setText("ERREUR: impossible d'ouvrir la caméra.");
        m_status->setStyleSheet("color:#EF9A9A; font-size:13px;");
        m_captureBtn->setEnabled(false);
    }

    m_previewTimer = new QTimer(this);
    connect(m_previewTimer, &QTimer::timeout,
            this, &FaceEnrollDialog::showPreview);
    m_previewTimer->start(80);
}

FaceEnrollDialog::~FaceEnrollDialog()
{
    m_previewTimer->stop();
    if (m_cap.isOpened()) m_cap.release();
    if (m_process) { m_process->kill(); m_process->deleteLater(); }
}

void FaceEnrollDialog::showPreview()
{
    if (!m_cap.isOpened()) return;
    cv::Mat frame;
    m_cap >> frame;
    if (frame.empty()) return;
    cv::flip(frame, frame, 1);
    m_lastFrame = frame.clone();

    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);
    QImage img(rgb.data, rgb.cols, rgb.rows,
               (int)rgb.step, QImage::Format_RGB888);
    m_preview->setPixmap(
        QPixmap::fromImage(img).scaled(
            m_preview->size(), Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
}

void FaceEnrollDialog::onCaptureClicked()
{
    if (m_lastFrame.empty()) return;

    m_captureBtn->setEnabled(false);
    m_status->setText("Analyse du visage en cours...");
    m_status->setStyleSheet("color:#90CAF9; font-size:13px;");

    // Save current frame to temp file
    cv::imwrite(m_capturePath.toStdString(), m_lastFrame);

    // Launch Python
    m_process = new QProcess(this);
    connect(m_process,
            QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &FaceEnrollDialog::onEnrollFinished);

    m_process->start("python3", {m_scriptPath, m_capturePath});
}

void FaceEnrollDialog::onEnrollFinished(int exitCode, QProcess::ExitStatus)
{
    QString output = QString(m_process->readAllStandardOutput()).trimmed();
    QString errout = QString(m_process->readAllStandardError()).trimmed();

    qDebug() << "enroll.py stdout:" << output;
    if (!errout.isEmpty()) qDebug() << "enroll.py stderr:" << errout;

    m_process->deleteLater();
    m_process = nullptr;

    if (exitCode != 0 || output == "NO_FACE" || output == "NO_IMAGE") {
        m_status->setText("Aucun visage détecté. Repositionnez-vous et réessayez.");
        m_status->setStyleSheet("color:#EF9A9A; font-size:13px;");
        m_captureBtn->setEnabled(true);
        return;
    }

    // Validate: should be 128 comma-separated doubles
    QStringList parts = output.split(',');
    if (parts.size() != 128) {
        m_status->setText("Erreur: embedding invalide (" +
                          QString::number(parts.size()) + " valeurs).");
        m_status->setStyleSheet("color:#EF9A9A; font-size:13px;");
        m_captureBtn->setEnabled(true);
        return;
    }

    // Save to Oracle
    QSqlQuery q;
    q.prepare("UPDATE pecheurs SET face_embedding = :emb WHERE id = :id");
    q.bindValue(":emb", output);
    q.bindValue(":id",  m_fishermanId);

    if (q.exec()) {
        m_status->setText("Visage enregistré avec succès !");
        m_status->setStyleSheet(
            "color:#A5D6A7; font-size:14px; font-weight:bold;");
        QTimer::singleShot(1500, this, &QDialog::accept);
    } else {
        m_status->setText("Erreur DB: " + q.lastError().text());
        m_status->setStyleSheet("color:#EF9A9A; font-size:13px;");
        m_captureBtn->setEnabled(true);
    }
}
