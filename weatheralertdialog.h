#ifndef WEATHERALERTDIALOG_H
#define WEATHERALERTDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "smsservice.h"

class WeatherAlertDialog : public QDialog
{
    Q_OBJECT
public:
    explicit WeatherAlertDialog(SmsService *sms, QWidget *parent = nullptr);

private slots:
    void onAnalyzeClicked();
    void onGroqReply(QNetworkReply *reply);
    void onSendAlertClicked();

private:
    QLineEdit   *m_windSpeed;
    QLineEdit   *m_waveHeight;
    QLineEdit   *m_visibility;
    QLineEdit   *m_temperature;
    QComboBox   *m_condition;
    QLabel      *m_dangerLabel;
    QTextEdit   *m_analysisResult;
    QPushButton *m_analyzeBtn;
    QPushButton *m_sendAlertBtn;

    SmsService             *m_sms;
    QNetworkAccessManager  *m_net;
    int                     m_dangerLevel;
    QString                 m_alertText;

    const QString GROQ_API_KEY = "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";
   const QString GROQ_MODEL = "llama-3.3-70b-versatile";

    void buildUI();
    void parseDangerResponse(const QString &response);
    void updateDangerUI(int level);
    QStringList getAllFishermenAtSeaChatIds();
};

#endif
