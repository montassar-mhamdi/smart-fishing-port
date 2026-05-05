#include "faceauthdialog.h"
#include "connexion.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>

static const int SCAN_EVERY   = 15;   // run recognition every N frames (~1.5s at 10fps)
static const int RESULT_HOLD  = 30;   // frames to show result before rescanning

FaceAuthDialog::FaceAuthDialog(QWidget *parent)
    : QDialog(parent)
    , m_serial(nullptr)
    , m_process(nullptr)
    , m_processing(false)
    , m_frameCount(0)
    , m_cooldown(0)
{
    setWindowTitle("Contrôle d'accès — Port Manager");
    setWindowState(Qt::WindowFullScreen);
    setStyleSheet("background-color:#0D1B2A;");

    m_capturePath    = QDir::tempPath() + "/face_auth.jpg";
    m_embeddingsPath = QDir::tempPath() + "/embeddings.json";
    m_scriptPath     = QApplication::applicationDirPath() + "/recognize.py";

    // ── UI ────────────────────────────────────────────────────────────────────
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(20, 20, 20, 20);
    root->setSpacing(15);

    auto *header = new QLabel("SYSTÈME DE CONTRÔLE D'ACCÈS — PORT", this);
    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet(
        "color:#4FC3F7; font-size:22px; font-weight:bold;"
        "letter-spacing:3px; padding:10px;");
    root->addWidget(header);

    m_videoLabel = new QLabel(this);
    m_videoLabel->setAlignment(Qt::AlignCenter);
    m_videoLabel->setMinimumSize(640, 480);
    m_videoLabel->setStyleSheet(
        "border:3px solid #1E3A5F; border-radius:8px; background-color:#060F18;");
    root->addWidget(m_videoLabel, 1);

    m_statusLabel = new QLabel("Chargement des données...", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("color:#90CAF9; font-size:16px; padding:8px;");
    root->addWidget(m_statusLabel);

    m_resultLabel = new QLabel(this);
    m_resultLabel->setAlignment(Qt::AlignCenter);
    m_resultLabel->setVisible(false);
    m_resultLabel->setMinimumHeight(60);
    m_resultLabel->setStyleSheet(
        "font-size:28px; font-weight:bold; border-radius:10px; padding:12px;");
    root->addWidget(m_resultLabel);

    m_nameLabel = new QLabel(this);
    m_nameLabel->setAlignment(Qt::AlignCenter);
    m_nameLabel->setVisible(false);
    m_nameLabel->setStyleSheet("color:#A5D6A7; font-size:20px; padding:5px;");
    root->addWidget(m_nameLabel);

    // ── LCD serial row ────────────────────────────────────────────────────────
    auto *lcdRow = new QHBoxLayout;
    QLabel *lcdPortLbl = new QLabel("Port LCD:", this);
    lcdPortLbl->setStyleSheet("color:#90CAF9; font-size:13px;");
    lcdRow->addWidget(lcdPortLbl);

    m_portCombo = new QComboBox(this);
    m_portCombo->setFixedWidth(140);
    m_portCombo->setStyleSheet(
        "QComboBox { background:#0D2137; color:#90CAF9; border:1px solid #2C5F8A;"
        "  border-radius:4px; padding:4px; font-size:13px; }"
        "QComboBox QAbstractItemView { background:#0D2137; color:#90CAF9; }");
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        const QString name = info.portName();
        if (name.startsWith("ttyACM") || name.startsWith("ttyUSB"))
            m_portCombo->addItem(name);
    }
    lcdRow->addWidget(m_portCombo);

    m_connectLcdBtn = new QPushButton("Connecter LCD", this);
    m_connectLcdBtn->setFixedHeight(36);
    m_connectLcdBtn->setStyleSheet(
        "QPushButton { background:#1E3A5F; color:#90CAF9; border:1px solid #2C5F8A;"
        "  border-radius:6px; font-size:13px; padding:0 14px; }"
        "QPushButton:hover { background:#2C5F8A; }");
    lcdRow->addWidget(m_connectLcdBtn);
    connect(m_connectLcdBtn, &QPushButton::clicked, this, &FaceAuthDialog::onConnectLcdClicked);

    m_lcdStatusLabel = new QLabel("Non connecté", this);
    m_lcdStatusLabel->setStyleSheet("color:#EF9A9A; font-size:12px; padding-left:8px;");
    lcdRow->addWidget(m_lcdStatusLabel);
    lcdRow->addStretch();
    root->addLayout(lcdRow);

    m_closeBtn = new QPushButton("✕  Fermer", this);
    m_closeBtn->setFixedHeight(48);
    m_closeBtn->setStyleSheet(
        "QPushButton { background:#1E3A5F; color:#90CAF9; border:1px solid #2C5F8A;"
        "   border-radius:8px; font-size:15px; padding:0 30px; }"
        "QPushButton:hover { background:#2C5F8A; }");
    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    btnRow->addWidget(m_closeBtn);
    root->addLayout(btnRow);
    connect(m_closeBtn, &QPushButton::clicked, this, &QDialog::close);

    // ── Load embeddings from DB into JSON file ────────────────────────────────
    loadEmbeddingsFromDB();

    if (!QFile::exists(m_scriptPath)) {
        m_statusLabel->setText("ERREUR: recognize.py introuvable dans " + m_scriptPath);
        m_statusLabel->setStyleSheet("color:#EF9A9A; font-size:13px;");
        return;
    }

    // ── Camera ────────────────────────────────────────────────────────────────
    m_cap.open(0);
    if (!m_cap.isOpened()) {
        m_statusLabel->setText("ERREUR: impossible d'ouvrir la caméra.");
        m_statusLabel->setStyleSheet("color:#EF9A9A; font-size:14px;");
        return;
    }

    m_statusLabel->setText("Positionnez-vous face à la caméra...");

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &FaceAuthDialog::processFrame);
    m_timer->start(100);
}

FaceAuthDialog::~FaceAuthDialog()
{
    if (m_timer) m_timer->stop();
    if (m_cap.isOpened()) m_cap.release();
    if (m_process) {
        m_process->disconnect();       // prevent finished() firing on dead UI
        m_process->kill();
        m_process->waitForFinished(500);
        delete m_process;
        m_process = nullptr;
    }
    if (m_serial && m_serial->isOpen()) m_serial->close();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Load all embeddings from DB → write /tmp/embeddings.json
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::loadEmbeddingsFromDB()
{
    m_records.clear();
    QJsonArray arr;

    QSqlQuery q("SELECT id, nom, prenom, face_embedding FROM pecheurs "
                "WHERE face_embedding IS NOT NULL");

    while (q.next()) {
        int     id     = q.value(0).toInt();
        QString nom    = q.value(1).toString();
        QString prenom = q.value(2).toString();
        QString raw    = q.value(3).toString();

        QStringList parts = raw.split(',');
        if (parts.size() != 128) continue;

        QJsonArray embArr;
        for (const QString &p : parts) embArr.append(p.toDouble());

        QJsonObject obj;
        obj["id"]        = id;
        obj["embedding"] = embArr;
        arr.append(obj);

        FishermanRecord rec;
        rec.id     = id;
        rec.nom    = nom;
        rec.prenom = prenom;
        m_records.append(rec);
    }

    // Write JSON file for Python
    QFile f(m_embeddingsPath);
    if (f.open(QFile::WriteOnly)) {
        f.write(QJsonDocument(arr).toJson(QJsonDocument::Compact));
        f.close();
    }

    qDebug() << "Loaded" << m_records.size() << "face embeddings from DB";

    if (m_records.isEmpty()) {
        m_statusLabel->setText(
            "Aucun visage enregistré dans la base.\n"
            "Utilisez le bouton 'Enregistrer visage' sur un pêcheur d'abord.");
        m_statusLabel->setStyleSheet("color:#FFB74D; font-size:14px;");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Main loop — called every 100ms
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::processFrame()
{
    if (!m_cap.isOpened()) return;

    cv::Mat frame;
    m_cap >> frame;
    if (frame.empty()) return;
    cv::flip(frame, frame, 1);
    m_lastFrame = frame.clone();

    showFrame(frame);

    // Cooldown: hold result display, don't scan
    if (m_cooldown > 0) {
        --m_cooldown;
        if (m_cooldown == 0) resetUI();
        return;
    }

    // Don't start new process if one is running
    if (m_processing) return;
    if (m_records.isEmpty()) return;

    ++m_frameCount;
    if (m_frameCount < SCAN_EVERY) return;
    m_frameCount = 0;

    // Save frame + launch Python
    cv::imwrite(m_capturePath.toStdString(), m_lastFrame);

    m_processing = true;
    m_statusLabel->setText("Identification en cours...");

    m_process = new QProcess(this);
    connect(m_process,
            QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &FaceAuthDialog::onRecognizeFinished);

    m_process->start("python3",
                     {m_scriptPath, m_capturePath, m_embeddingsPath});
}

// ─────────────────────────────────────────────────────────────────────────────
//  Python finished → parse result
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::onRecognizeFinished(int, QProcess::ExitStatus)
{
    QString output = QString(m_process->readAllStandardOutput()).trimmed();
    QString errout = QString(m_process->readAllStandardError()).trimmed();

    qDebug() << "recognize.py output:" << output;
    if (!errout.isEmpty()) qDebug() << "recognize.py stderr:" << errout;

    m_process->deleteLater();
    m_process    = nullptr;
    m_processing = false;

    if (output.startsWith("MATCH:")) {
        int matchId = output.mid(6).toInt();
        showGranted(matchId);
    } else if (output == "NO_FACE") {
        m_statusLabel->setText("Positionnez-vous face à la caméra...");
        m_statusLabel->setStyleSheet("color:#90CAF9; font-size:16px; padding:8px;");
    } else {
        // UNKNOWN or NO_RECORDS
        showDenied();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Show camera frame in label
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::showFrame(const cv::Mat &frame)
{
    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);
    QImage img(rgb.data, rgb.cols, rgb.rows,
               (int)rgb.step, QImage::Format_RGB888);
    m_videoLabel->setPixmap(
        QPixmap::fromImage(img).scaled(
            m_videoLabel->size(), Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
}

// ─────────────────────────────────────────────────────────────────────────────
//  Access GRANTED
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::showGranted(int id)
{
    m_cooldown = RESULT_HOLD;
    updateStatusInDB(id);

    // Find name
    QString nom = "Inconnu", prenom = "";
    for (const auto &rec : m_records) {
        if (rec.id == id) { nom = rec.nom; prenom = rec.prenom; break; }
    }

    m_resultLabel->setText("✔  ACCÈS AUTORISÉ");
    m_resultLabel->setStyleSheet(
        "color:#1B5E20; background-color:#A5D6A7; font-size:28px;"
        "font-weight:bold; border-radius:10px; padding:12px;");
    m_resultLabel->setVisible(true);

    m_nameLabel->setText(QString("Bienvenue, %1 %2").arg(prenom, nom));
    m_nameLabel->setVisible(true);

    m_statusLabel->setText("");
    m_videoLabel->setStyleSheet(
        "border:5px solid #4CAF50; border-radius:8px; background-color:#060F18;");

    // Send name to LCD fresh from DB
    sendNameToLcd(id);

    QApplication::beep();
    emit accessGranted(id);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Access DENIED
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::showDenied()
{
    m_cooldown = RESULT_HOLD;

    m_resultLabel->setText("✘  ACCÈS REFUSÉ — Personne non reconnue");
    m_resultLabel->setStyleSheet(
        "color:#B71C1C; background-color:#FFCDD2; font-size:24px;"
        "font-weight:bold; border-radius:10px; padding:12px;");
    m_resultLabel->setVisible(true);

    m_nameLabel->setVisible(false);
    m_statusLabel->setText("Visage inconnu dans la base de données.");
    m_statusLabel->setStyleSheet("color:#EF9A9A; font-size:15px; padding:8px;");
    m_videoLabel->setStyleSheet(
        "border:5px solid #EF5350; border-radius:8px; background-color:#060F18;");
}

// ─────────────────────────────────────────────────────────────────────────────
//  Reset UI after cooldown
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::resetUI()
{
    m_resultLabel->setVisible(false);
    m_nameLabel->setVisible(false);
    m_statusLabel->setText("Positionnez-vous face à la caméra...");
    m_statusLabel->setStyleSheet("color:#90CAF9; font-size:16px; padding:8px;");
    m_videoLabel->setStyleSheet(
        "border:3px solid #1E3A5F; border-radius:8px; background-color:#060F18;");
}

// ─────────────────────────────────────────────────────────────────────────────
//  DB: update statut + last_login
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::updateStatusInDB(int id)
{
    QSqlQuery q;
    q.prepare("UPDATE pecheurs SET statut = 'En mer', "
              "departure_time = CURRENT_TIMESTAMP, "
              "warned_5h30 = 0 "
              "WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec())
        qDebug() << "updateStatusInDB error:" << q.lastError().text();
}

// ─────────────────────────────────────────────────────────────────────────────
//  LCD serial: connect / disconnect toggle
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::onConnectLcdClicked()
{
    if (m_serial && m_serial->isOpen()) {
        m_serial->close();
        m_connectLcdBtn->setText("Connecter LCD");
        m_lcdStatusLabel->setText("Déconnecté");
        m_lcdStatusLabel->setStyleSheet("color:#EF9A9A; font-size:12px; padding-left:8px;");
        return;
    }

    QString portName = m_portCombo->currentText();
    if (portName.isEmpty()) {
        m_lcdStatusLabel->setText("Aucun port");
        return;
    }

    if (!m_serial) m_serial = new QSerialPort(this);

    m_serial->setPortName(portName);
    m_serial->setBaudRate(QSerialPort::Baud9600);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    if (m_serial->open(QIODevice::ReadWrite)) {
        m_connectLcdBtn->setText("Déconnecter LCD");
        m_lcdStatusLabel->setText("Connecté: " + portName);
        m_lcdStatusLabel->setStyleSheet("color:#A5D6A7; font-size:12px; padding-left:8px;");
    } else {
        m_lcdStatusLabel->setText("Erreur: " + m_serial->errorString());
        m_lcdStatusLabel->setStyleSheet("color:#EF9A9A; font-size:12px; padding-left:8px;");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Query DB by id, send NAME:<prenom NOM> to Arduino LCD (max 16 chars)
// ─────────────────────────────────────────────────────────────────────────────
void FaceAuthDialog::sendNameToLcd(int fishermanId)
{
    if (!m_serial || !m_serial->isOpen()) return;

    QSqlQuery q;
    q.prepare("SELECT nom, prenom FROM pecheurs WHERE id = :id");
    q.bindValue(":id", fishermanId);

    QString name;
    if (q.exec() && q.next()) {
        name = q.value("prenom").toString() + " " +
               q.value("nom").toString().toUpper();
    } else {
        qDebug() << "sendNameToLcd: DB error" << q.lastError().text();
        name = "INCONNU";
    }

    if (name.length() > 16)
        name = name.left(16);

    QByteArray msg = ("NAME:" + name + "\n").toUtf8();
    m_serial->write(msg);
    m_serial->flush();
    qDebug() << "LCD ←" << msg.trimmed();
}
