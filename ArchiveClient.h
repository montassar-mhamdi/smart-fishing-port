#ifndef ARCHIVECLIENT_H
#define ARCHIVECLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QString>
#include <QStringList>

class ArchiveClient : public QObject
{
    Q_OBJECT
public:
    explicit ArchiveClient(QObject *parent = nullptr);
    ~ArchiveClient();

    // Returns true if server sent ACK confirming disk write
    // rows = list of pipe-delimited strings, one per transaction
    bool sendBatch(const QStringList& rows);

    // Quick check before attempting a full batch
    bool isServerReachable();

private:
    QTcpSocket* m_socket;
    QString     m_serverIp;
    quint16     m_serverPort;
};

#endif // ARCHIVECLIENT_H
