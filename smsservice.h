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
    const QString BOT_TOKEN = "8368020366:AAF1Ax7m8rAwspGZiKqcbImdGwmInudq3mw";
};

#endif
