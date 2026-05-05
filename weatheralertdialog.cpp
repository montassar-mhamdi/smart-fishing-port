#include "weatheralertdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QNetworkRequest>
#include <QMessageBox>
#include <QSqlQuery>
#include <QRegularExpression>
#include <QDebug>

WeatherAlertDialog::WeatherAlertDialog(SmsService *sms, QWidget *parent)
    : QDialog(parent)
    , m_sms(sms)
    , m_net(new QNetworkAccessManager(this))
    , m_dangerLevel(0)
{
    setWindowTitle("Analyse Météo — Alerte IA");
    setMinimumWidth(600);
    buildUI();
    connect(m_net, &QNetworkAccessManager::finished,
            this, &WeatherAlertDialog::onGroqReply);
}

void WeatherAlertDialog::buildUI()
{
    auto *root = new QVBoxLayout(this);
    root->setSpacing(12);

    auto *title = new QLabel("🌊  Analyse Météo & Alerte Pêcheurs", this);
    title->setStyleSheet("font-size:18px; font-weight:bold; color:#1E3A5F; padding:8px;");
    title->setAlignment(Qt::AlignCenter);
    root->addWidget(title);

    auto *formBox = new QGroupBox("Conditions Météorologiques", this);
    auto *grid    = new QGridLayout(formBox);

    grid->addWidget(new QLabel("Vitesse du vent (km/h):"), 0, 0);
    m_windSpeed = new QLineEdit(this); m_windSpeed->setPlaceholderText("ex: 45");
    grid->addWidget(m_windSpeed, 0, 1);

    grid->addWidget(new QLabel("Hauteur des vagues (m):"), 1, 0);
    m_waveHeight = new QLineEdit(this); m_waveHeight->setPlaceholderText("ex: 2.5");
    grid->addWidget(m_waveHeight, 1, 1);

    grid->addWidget(new QLabel("Visibilité (km):"), 2, 0);
    m_visibility = new QLineEdit(this); m_visibility->setPlaceholderText("ex: 8");
    grid->addWidget(m_visibility, 2, 1);

    grid->addWidget(new QLabel("Température (°C):"), 3, 0);
    m_temperature = new QLineEdit(this); m_temperature->setPlaceholderText("ex: 22");
    grid->addWidget(m_temperature, 3, 1);

    grid->addWidget(new QLabel("Condition générale:"), 4, 0);
    m_condition = new QComboBox(this);
    m_condition->addItems({"Ciel dégagé", "Nuageux", "Pluie légère",
                           "Pluie forte", "Orage", "Tempête", "Brouillard"});
    grid->addWidget(m_condition, 4, 1);

    root->addWidget(formBox);

    m_analyzeBtn = new QPushButton("🔍  Analyser le Danger (IA)", this);
    m_analyzeBtn->setStyleSheet(
        "QPushButton { background:#1565C0; color:white; border:none;"
        "border-radius:8px; padding:12px; font-size:15px; font-weight:bold; }"
        "QPushButton:hover { background:#1976D2; }");
    connect(m_analyzeBtn, &QPushButton::clicked, this, &WeatherAlertDialog::onAnalyzeClicked);
    root->addWidget(m_analyzeBtn);

    m_dangerLabel = new QLabel("— En attente d'analyse —", this);
    m_dangerLabel->setAlignment(Qt::AlignCenter);
    m_dangerLabel->setMinimumHeight(50);
    m_dangerLabel->setStyleSheet(
        "font-size:16px; font-weight:bold; border-radius:8px;"
        "padding:10px; background:#ECEFF1; color:#546E7A;");
    root->addWidget(m_dangerLabel);

    m_analysisResult = new QTextEdit(this);
    m_analysisResult->setReadOnly(true);
    m_analysisResult->setMinimumHeight(120);
    m_analysisResult->setPlaceholderText("Le résultat de l'analyse apparaîtra ici...");
    root->addWidget(m_analysisResult);

    m_sendAlertBtn = new QPushButton("🚨  Envoyer Alerte à Tous les Pêcheurs en Mer", this);
    m_sendAlertBtn->setEnabled(false);
    m_sendAlertBtn->setStyleSheet(
        "QPushButton { background:#C62828; color:white; border:none;"
        "border-radius:8px; padding:12px; font-size:15px; font-weight:bold; }"
        "QPushButton:hover  { background:#D32F2F; }"
        "QPushButton:disabled { background:#BDBDBD; color:#757575; }");
    connect(m_sendAlertBtn, &QPushButton::clicked,
            this, &WeatherAlertDialog::onSendAlertClicked);
    root->addWidget(m_sendAlertBtn);
}

void WeatherAlertDialog::onAnalyzeClicked()
{
    m_analyzeBtn->setEnabled(false);
    m_analyzeBtn->setText("⏳  Analyse en cours...");
    m_sendAlertBtn->setEnabled(false);
    m_dangerLabel->setText("Interrogation de l'IA...");

    QString prompt = QString(
                         "Tu es un expert en sécurité maritime. "
                         "Analyse ces conditions météo pour la pêche en mer et réponds EXACTEMENT dans ce format:\n"
                         "DANGER_LEVEL: [chiffre de 1 à 5]\n"
                         "SUMMARY: [une phrase résumant le danger en français]\n"
                         "DETAILS: [2-3 phrases d'explication en français]\n"
                         "RECOMMENDATION: [conseil court en français pour les pêcheurs]\n\n"
                         "Conditions:\n"
                         "- Vent: %1 km/h\n"
                         "- Vagues: %2 m\n"
                         "- Visibilité: %3 km\n"
                         "- Température: %4 °C\n"
                         "- Condition: %5\n\n"
                         "Échelle: 1=aucun risque, 2=faible, 3=modéré, 4=dangereux, 5=extrême. "
                         "Réponds UNIQUEMENT avec le format demandé, rien d'autre."
                         ).arg(m_windSpeed->text(), m_waveHeight->text(),
                              m_visibility->text(), m_temperature->text(),
                              m_condition->currentText());

    // ── Build Groq HTTP request (reconstructed lines 253–262) ──────────
    QJsonObject message;
    message["role"]    = "user";
    message["content"] = prompt;

    QJsonObject body;
    body["model"]      = GROQ_MODEL;
    body["max_tokens"] = 300;
    body["messages"]   = QJsonArray{ message };

    QNetworkRequest request(QUrl("https://api.groq.com/openai/v1/chat/completions"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + GROQ_API_KEY).toUtf8());

    m_net->post(request, QJsonDocument(body).toJson());
    // ────────────────────────────────────────────────────────────────────
}

void WeatherAlertDialog::onGroqReply(QNetworkReply *reply)
{
    m_analyzeBtn->setEnabled(true);
    m_analyzeBtn->setText("🔍  Analyser le Danger (IA)");

    // Always read the body — even on error it contains the real message
    QByteArray responseBody = reply->readAll();
    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    qDebug() << "HTTP Status:" << httpStatus;
    qDebug() << "Response body:" << responseBody;

    if (reply->error() != QNetworkReply::NoError) {
        QString detail = QString("HTTP %1\n%2\n\nBody: %3")
        .arg(httpStatus)
            .arg(reply->errorString())
            .arg(QString(responseBody));
        m_dangerLabel->setText("❌ Erreur HTTP " + QString::number(httpStatus));
        m_analysisResult->setText(detail);
        reply->deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(responseBody);
    reply->deleteLater();

    QString content = doc["choices"][0]["message"]["content"].toString().trimmed();
    qDebug() << "Groq response:" << content;
    parseDangerResponse(content);
}
void WeatherAlertDialog::parseDangerResponse(const QString &response)
{
    int level = 1;
    QRegularExpression reLvl("DANGER_LEVEL:\\s*(\\d)");
    auto m = reLvl.match(response);
    if (m.hasMatch()) level = m.captured(1).toInt();

    auto extract = [&](const QString &key, const QString &nextKey) -> QString {
        QRegularExpression re(key + ":\\s*(.+?)(?=" + nextKey + ":|$)",
                              QRegularExpression::DotMatchesEverythingOption);
        auto match = re.match(response);
        return match.hasMatch() ? match.captured(1).trimmed() : "";
    };

    QString summary        = extract("SUMMARY",        "DETAILS");
    QString details        = extract("DETAILS",        "RECOMMENDATION");
    QString recommendation = extract("RECOMMENDATION", "XXXXXXXX");

    m_dangerLevel = level;
    m_alertText   = QString("🌊 ALERTE MÉTÉO — PORT MANAGER\n\n%1\n\n%2\n\n📋 %3")
                      .arg(summary, details, recommendation);

    m_analysisResult->setText(
        QString("📋 %1\n\n%2\n\n💡 Recommandation: %3")
            .arg(summary, details, recommendation));

    updateDangerUI(level);
}

void WeatherAlertDialog::updateDangerUI(int level)
{
    struct Info { QString label; QString color; QString bg; bool send; };
    static const Info infos[] = {
                                 {},
                                 {"Niveau 1 — AUCUN RISQUE",   "#1B5E20", "#C8E6C9", false},
                                 {"Niveau 2 — RISQUE FAIBLE",  "#33691E", "#DCEDC8", false},
                                 {"Niveau 3 — RISQUE MODÉRÉ",  "#E65100", "#FFE0B2", true },
                                 {"Niveau 4 — DANGEREUX",      "#B71C1C", "#FFCDD2", true },
                                 {"Niveau 5 — EXTRÊME 🚨",     "#FFFFFF", "#B71C1C", true },
                                 };
    if (level < 1 || level > 5) return;
    const auto &info = infos[level];

    m_dangerLabel->setText(info.label);
    m_dangerLabel->setStyleSheet(
        QString("font-size:18px; font-weight:bold; border-radius:8px; padding:10px;"
                "color:%1; background-color:%2;").arg(info.color, info.bg));

    m_sendAlertBtn->setEnabled(info.send);
}

void WeatherAlertDialog::onSendAlertClicked()
{
    QStringList chatIds = getAllFishermenAtSeaChatIds();

    if (chatIds.isEmpty()) {
        QMessageBox::information(this, "Aucun pêcheur",
                                 "Aucun pêcheur n'est actuellement en mer.");
        return;
    }

    if (QMessageBox::warning(this, "Confirmer l'envoi",
                             QString("Envoyer une alerte météo à <b>%1 pêcheur(s)</b> en mer. Confirmer?")
                                 .arg(chatIds.size()),
                             QMessageBox::Yes | QMessageBox::Cancel) != QMessageBox::Yes) return;

    if (m_sms) m_sms->sendBulk(chatIds, m_alertText);

    QMessageBox::information(this, "Alertes envoyées",
                             QString("%1 alerte(s) envoyée(s) avec succès.").arg(chatIds.size()));
}

QStringList WeatherAlertDialog::getAllFishermenAtSeaChatIds()
{
    QStringList ids;
    QSqlQuery q("SELECT telegram_chat_id FROM pecheurs "
                "WHERE statut = 'En mer' AND telegram_chat_id IS NOT NULL");
    while (q.next()) {
        QString id = q.value(0).toString().trimmed();
        if (!id.isEmpty()) ids << id;
    }
    return ids;
}
