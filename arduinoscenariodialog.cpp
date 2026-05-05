#include "arduinoscenariodialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QDateTime>
#include <QSerialPortInfo>
#include <QMessageBox>
#include <QCloseEvent>
#include <QSqlQuery>
#include <QSqlError>
#include "connexion.h"

// ── DB note ──────────────────────────────────────────────────────────────────
// The pecheurs table must have:  rfid_uid VARCHAR(20)
// Assign each fisherman's card UID from the GPecheurs page or directly in DB.
// ─────────────────────────────────────────────────────────────────────────────

ArduinoScenarioDialog::ArduinoScenarioDialog(QWidget *parent)
    : QDialog(parent)
    , m_serial(nullptr)
{
    setWindowTitle("Arduino Scenario — RFID Access");
    setMinimumSize(480, 420);

    buildUi();

    m_serial = new QSerialPort(this);
    connect(m_serial, &QSerialPort::readyRead, this, &ArduinoScenarioDialog::onReadyRead);

    onRefreshPorts();
}

ArduinoScenarioDialog::~ArduinoScenarioDialog() {}

// ── UI ────────────────────────────────────────────────────────────────────────

void ArduinoScenarioDialog::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setSpacing(10);
    root->setContentsMargins(14, 14, 14, 14);

    // Port selection
    auto *portGroup = new QGroupBox("Serial Connection");
    auto *portRow   = new QHBoxLayout(portGroup);
    portRow->addWidget(new QLabel("Port:"));
    m_portCombo = new QComboBox();
    m_portCombo->setMinimumWidth(120);
    m_refreshBtn = new QPushButton("↺  Refresh");
    portRow->addWidget(m_portCombo, 1);
    portRow->addWidget(m_refreshBtn);
    root->addWidget(portGroup);

    // Connect / Disconnect toggle
    m_startBtn = new QPushButton("▶   Connect");
    m_startBtn->setFixedHeight(42);
    m_startBtn->setStyleSheet(
        "QPushButton { font-size:14px; font-weight:bold; background:#1B5E20; color:white; border-radius:8px; }"
        "QPushButton:hover { background:#2E7D32; }"
        "QPushButton:pressed { background:#388E3C; }");
    root->addWidget(m_startBtn);

    // Status
    m_statusLabel = new QLabel("Status: Idle — select a port and press Connect");
    m_statusLabel->setStyleSheet("font-weight:bold; color:#555;");
    root->addWidget(m_statusLabel);

    // RFID card display area
    auto *cardGroup = new QGroupBox("RFID Reader");
    auto *cardCol   = new QVBoxLayout(cardGroup);
    cardCol->setSpacing(8);

    QLabel *uidTitle = new QLabel("Card UID");
    uidTitle->setAlignment(Qt::AlignCenter);
    uidTitle->setStyleSheet("font-size:11px; color:#888; font-weight:bold;");
    cardCol->addWidget(uidTitle);

    m_uidLabel = new QLabel("—");
    m_uidLabel->setAlignment(Qt::AlignCenter);
    m_uidLabel->setStyleSheet(
        "font-size:14px; font-family:monospace; color:#90CAF9;"
        "background:#1a2a3a; border-radius:6px; padding:6px;");
    cardCol->addWidget(m_uidLabel);

    QLabel *resultTitle = new QLabel("Identified Fisherman");
    resultTitle->setAlignment(Qt::AlignCenter);
    resultTitle->setStyleSheet("font-size:11px; color:#888; font-weight:bold; margin-top:6px;");
    cardCol->addWidget(resultTitle);

    m_resultLabel = new QLabel("—");
    m_resultLabel->setAlignment(Qt::AlignCenter);
    m_resultLabel->setWordWrap(true);
    m_resultLabel->setStyleSheet(
        "font-size:26px; font-weight:bold; color:#1565C0; padding:18px;"
        "background:#E3F2FD; border-radius:8px; border:2px solid #90CAF9;");
    cardCol->addWidget(m_resultLabel);

    root->addWidget(cardGroup);

    // Log console
    QLabel *logTitle = new QLabel("Console Log");
    logTitle->setStyleSheet("font-size:11px; color:#888; font-weight:bold; margin-top:4px;");
    root->addWidget(logTitle);

    m_logEdit = new QTextEdit();
    m_logEdit->setReadOnly(true);
    m_logEdit->setMaximumHeight(110);
    m_logEdit->setStyleSheet("font-family:monospace; font-size:11px; background:#1e1e1e; color:#d4d4d4;");
    root->addWidget(m_logEdit);

    connect(m_refreshBtn, &QPushButton::clicked, this, &ArduinoScenarioDialog::onRefreshPorts);
    connect(m_startBtn,   &QPushButton::clicked, this, &ArduinoScenarioDialog::onStartClicked);
}

// ── Port helpers ──────────────────────────────────────────────────────────────

void ArduinoScenarioDialog::onRefreshPorts()
{
    m_portCombo->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : ports) {
        QString label = info.portName();
        if (!info.description().isEmpty())
            label += "  (" + info.description() + ")";
        m_portCombo->addItem(label, info.portName());
    }
    if (m_portCombo->count() == 0)
        m_portCombo->addItem("No ports found");
    log("Ports refreshed — " + QString::number(ports.count()) + " found.");
}

// ── Connect / Disconnect toggle ───────────────────────────────────────────────

void ArduinoScenarioDialog::onStartClicked()
{
    // If already open, act as disconnect
    if (m_serial->isOpen()) {
        m_serial->close();
        m_lineBuf.clear();
        m_startBtn->setText("▶   Connect");
        m_startBtn->setStyleSheet(
            "QPushButton { font-size:14px; font-weight:bold; background:#1B5E20; color:white; border-radius:8px; }"
            "QPushButton:hover { background:#2E7D32; }"
            "QPushButton:pressed { background:#388E3C; }");
        setStatus("Disconnected", "#555");
        log("Serial closed.");
        return;
    }

    QString portName = m_portCombo->currentData().toString();
    if (portName.isEmpty()) {
        QMessageBox::warning(this, "No Port", "Please select a valid serial port.");
        return;
    }

    m_lineBuf.clear();
    m_uidLabel->setText("—");
    m_resultLabel->setText("—");
    m_resultLabel->setStyleSheet(
        "font-size:26px; font-weight:bold; color:#1565C0; padding:18px;"
        "background:#E3F2FD; border-radius:8px; border:2px solid #90CAF9;");

    m_serial->setPortName(portName);
    m_serial->setBaudRate(QSerialPort::Baud9600);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    if (!m_serial->open(QIODevice::ReadWrite)) {
        QMessageBox::critical(this, "Serial Error",
                              "Cannot open " + portName + ":\n" + m_serial->errorString());
        return;
    }

    log("Serial opened: " + portName + " @ 9600");
    m_startBtn->setText("■   Disconnect");
    m_startBtn->setStyleSheet(
        "QPushButton { font-size:14px; font-weight:bold; background:#B71C1C; color:white; border-radius:8px; }"
        "QPushButton:hover { background:#C62828; }"
        "QPushButton:pressed { background:#D32F2F; }");
    setStatus("Waiting for RFID scan…", "#1565C0");
}

// ── Incoming serial data ──────────────────────────────────────────────────────

void ArduinoScenarioDialog::onReadyRead()
{
    m_lineBuf += QString::fromUtf8(m_serial->readAll());

    while (m_lineBuf.contains('\n')) {
        int idx     = m_lineBuf.indexOf('\n');
        QString line = m_lineBuf.left(idx).trimmed();
        m_lineBuf   = m_lineBuf.mid(idx + 1);

        if (line.isEmpty()) continue;
        log("← Arduino: " + line);

        if (line.startsWith("RFID:")) {
            QString uid = line.mid(5).trimmed().toUpper();
            m_uidLabel->setText(uid);
            lookupRfid(uid);
        }
    }
}

// ── RFID → DB lookup ─────────────────────────────────────────────────────────

void ArduinoScenarioDialog::lookupRfid(const QString &uid)
{
    log("DEBUG comparing UID: [" + uid + "] against DB");
    qWarning() << "RFID LOOKUP uid=" << uid;
    qWarning() << "DB open?" << QSqlDatabase::database().isOpen();
    setStatus("Looking up UID: " + uid + " …", "#E65100");

    QSqlQuery q(QSqlDatabase::database());
    q.prepare("SELECT id FROM pecheurs WHERE rfid_uid = :uid");
    q.bindValue(":uid", uid);

    if (!q.exec()) {
        qWarning() << "RFID DB error:" << q.lastError().text();
        log("DB error: " + q.lastError().text());
        setStatus("Database error", "#C62828");
        sendToArduino("NAME:DB_ERROR");
        return;
    }

    if (q.next()) {
        qWarning() << "RFID found id=" << q.value(0).toInt();
        queryAndDisplayName(q.value(0).toInt());
    } else {
        qWarning() << "RFID not found in DB - uid was:" << uid << "| DB has: F9:6F:3A:12";
        log("UID not registered: " + uid);
        setStatus("Unknown card", "#C62828");
        m_resultLabel->setText("Unknown card");
        m_resultLabel->setStyleSheet(
            "font-size:26px; font-weight:bold; color:#C62828; padding:18px;"
            "background:#FFEBEE; border-radius:8px; border:2px solid #EF9A9A;");
        sendToArduino("NAME:UNKNOWN");
    }
}

// ── Name query → LCD send (unchanged logic) ───────────────────────────────────

void ArduinoScenarioDialog::queryAndDisplayName(int fishermanId)
{
    QSqlQuery q(QSqlDatabase::database());
    q.prepare("SELECT nom, prenom FROM pecheurs WHERE id = :id");
    q.bindValue(":id", fishermanId);

    if (!q.exec() || !q.next()) {
        log("DB name query failed: " + q.lastError().text());
        setStatus("Name not found", "#C62828");
        sendToArduino("NAME:UNKNOWN_ID");
        return;
    }

    QString name = q.value("prenom").toString() + " " +
                   q.value("nom").toString().toUpper();
    log("Fisherman identified: " + name);

    // Truncate to 16 chars for LCD
    if (name.length() > 16)
        name = name.left(16);

    m_resultLabel->setText(name);
    m_resultLabel->setStyleSheet(
        "font-size:26px; font-weight:bold; color:#2E7D32; padding:18px;"
        "background:#E8F5E9; border-radius:8px; border:2px solid #66BB6A;");
    setStatus("Access granted → " + name, "#2E7D32");
    sendToArduino("NAME:" + name);
}

// ── Send to Arduino ───────────────────────────────────────────────────────────

void ArduinoScenarioDialog::sendToArduino(const QString &msg)
{
    if (m_serial && m_serial->isOpen()) {
        m_serial->write((msg + "\n").toUtf8());
        log("→ Arduino: " + msg);
    }
}

// ── Helpers ───────────────────────────────────────────────────────────────────

void ArduinoScenarioDialog::log(const QString &msg)
{
    QString ts = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logEdit->append(QString("[%1] %2").arg(ts, msg));
}

void ArduinoScenarioDialog::setStatus(const QString &text, const QString &color)
{
    m_statusLabel->setText("Status: " + text);
    m_statusLabel->setStyleSheet(QString("font-weight:bold; color:%1;").arg(color));
}

// ── Close ─────────────────────────────────────────────────────────────────────

void ArduinoScenarioDialog::closeEvent(QCloseEvent *event)
{
    if (m_serial && m_serial->isOpen())
        m_serial->close();
    event->accept();
}
