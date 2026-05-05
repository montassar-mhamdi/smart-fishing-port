#include "ArchiveClient.h"
#include <QDebug>

ArchiveClient::ArchiveClient(QObject *parent)
    : QObject(parent),
      m_serverIp("192.168.126.101"),
      m_serverPort(8080)
{
    m_socket = new QTcpSocket(this);
}

ArchiveClient::~ArchiveClient()
{
    if (m_socket->isOpen())
        m_socket->close();
}

// ============================================================
//  isServerReachable
//  Fast pre-check (1 second timeout) before attempting batch.
// ============================================================
bool ArchiveClient::isServerReachable()
{
    QTcpSocket probe;
    probe.connectToHost(m_serverIp, m_serverPort);
    bool ok = probe.waitForConnected(1000);
    probe.close();
    return ok;
}

// ============================================================
//  sendBatch
//  Protocol (updated to match server handshake):
//    Client → Server:  "INIT|FINANCE_MODULE\n"          ← handshake
//    Client → Server:  "ID|TITRE|MONTANT|DATE|...\n"    ← data rows
//                       ...
//                      "END\n"
//    Server → Client:  "ACK\n"
// ============================================================
bool ArchiveClient::sendBatch(const QStringList& rows)
{
    if (rows.isEmpty()) {
        qDebug() << "ArchiveClient: nothing to send.";
        return true; // nothing to do = success
    }

    qDebug() << "ArchiveClient: connecting to"
             << m_serverIp << ":" << m_serverPort
             << "— batch of" << rows.size() << "row(s)";

    m_socket->connectToHost(m_serverIp, m_serverPort);

    if (!m_socket->waitForConnected(3000)) {
        qDebug() << "ArchiveClient: connection failed —" << m_socket->errorString();
        return false;
    }

    qDebug() << "ArchiveClient: connected.";

    // ── HANDSHAKE — server requires this as the very first line ──
    m_socket->write("INIT|FINANCE_MODULE\n");
    m_socket->flush();
    qDebug() << "ArchiveClient: handshake sent.";

    // ── Send all data rows, one per line ─────────────────────────
    for (const QString& row : rows) {
        m_socket->write((row + "\n").toUtf8());
    }

    // ── END marker — tells server the batch is complete ──────────
    m_socket->write("END\n");
    m_socket->waitForBytesWritten(3000);
    qDebug() << "ArchiveClient: batch sent. Waiting for ACK...";

    // ── Wait for ACK from server ──────────────────────────────────
    if (!m_socket->waitForReadyRead(5000)) {
        qDebug() << "ArchiveClient: timeout waiting for ACK.";
        m_socket->close();
        return false;
    }

    QString response = QString::fromUtf8(m_socket->readAll()).trimmed();
    qDebug() << "ArchiveClient: server responded:" << response;

    m_socket->disconnectFromHost();

    if (response == "ACK") {
        qDebug() << "ArchiveClient: batch confirmed by server.";
        return true;
    }

    qDebug() << "ArchiveClient: unexpected response — treating as failure.";
    return false;
}
