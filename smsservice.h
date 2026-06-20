#ifndef SMSSERVICE_H
#define SMSSERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QStringList>

class SmsService : public QObject
{
    Q_OBJECT
public:
    explicit SmsService(QObject *parent = nullptr);
    void sendMessage(const QString &chatId, const QString &text);
    void sendBulk(const QStringList &chatIds, const QString &text);

private:
    QNetworkAccessManager *m_net;
    const QString BOT_TOKEN = "YOUR_TELEGRAM_BOT_TOKEN";
};

#endif
