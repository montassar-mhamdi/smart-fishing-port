#include "smsservice.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QUrl>
#include <QDebug>

SmsService::SmsService(QObject *parent)
    : QObject(parent)
    , m_net(new QNetworkAccessManager(this))
{}

void SmsService::sendMessage(const QString &chatId, const QString &text)
{
    if (chatId.trimmed().isEmpty()) return;

    QUrl url(QString("https://api.telegram.org/bot%1/sendMessage").arg(BOT_TOKEN));
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject body;
    body["chat_id"] = chatId;
    body["text"]    = text;

    QNetworkReply *reply = m_net->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, reply, [reply]() {
        if (reply->error() != QNetworkReply::NoError)
            qDebug() << "Telegram error:" << reply->errorString();
        else
            qDebug() << "Telegram sent OK";
        reply->deleteLater();
    });
}

void SmsService::sendBulk(const QStringList &chatIds, const QString &text)
{
    for (const QString &id : chatIds)
        sendMessage(id, text);
}
