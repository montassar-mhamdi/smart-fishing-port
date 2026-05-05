#include "historique.h"
#include <QDir>
#include <QStandardPaths>
#include <QPrinter>
#include <QTextDocument>

Historique::Historique()
{
    QString documentsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString dossierHistorique = documentsPath + "/PortManagerPro/Historique";

    QDir dir(dossierHistorique);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    m_fichierLog = dossierHistorique + "/historique_complet.log";

    QFile file(m_fichierLog);
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << "\n" << QString(80, '=') << "\n";
        stream << "NOUVELLE SESSION - " << getTimestamp() << "\n";
        stream << QString(80, '=') << "\n";
        file.close();
    }
}

Historique::~Historique() {}

Historique& Historique::getInstance()
{
    static Historique instance;
    return instance;
}

QString Historique::getTimestamp() const
{
    return QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm:ss");
}

QString Historique::actionToString(ActionType action) const
{
    switch(action) {
    case ActionType::CREATION:      return "CRÉATION";
    case ActionType::MODIFICATION:  return "MODIFICATION";
    case ActionType::SUPPRESSION:   return "SUPPRESSION";
    case ActionType::ARCHIVAGE:     return "ARCHIVAGE";
    case ActionType::RESTAURATION:  return "RESTAURATION";
    default:                        return "INCONNU";
    }
}

void Historique::enregistrerAction(ActionType action, const QString& produitNom,
                                   int produitId, const QString& details)
{
    QMutexLocker locker(&m_mutex);

    QString logEntry = QString("[%1] %2 | ID: %3 | Produit: %4")
                           .arg(getTimestamp())
                           .arg(actionToString(action))
                           .arg(produitId)
                           .arg(produitNom);

    if (!details.isEmpty()) {
        logEntry += " | Détails: " + details;
    }

    m_historique.append(logEntry);

    QFile file(m_fichierLog);
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << logEntry << "\n";
        file.close();
    }

    qDebug() << "[HISTORIQUE]" << logEntry;
}

void Historique::enregistrerModification(int produitId, const QString& produitNom,
                                         const QMap<QString, QString>& anciennesValeurs,
                                         const QMap<QString, QString>& nouvellesValeurs)
{
    QString details;
    for (auto it = anciennesValeurs.begin(); it != anciennesValeurs.end(); ++it) {
        QString champ = it.key();
        QString ancien = it.value();
        QString nouveau = nouvellesValeurs.value(champ, "");

        if (ancien != nouveau) {
            if (!details.isEmpty()) details += "; ";
            QString champAffichage = champ;
            if (champ == "prix_unitaire") champAffichage = "prix";
            details += QString("%1: '%2' → '%3'").arg(champAffichage, ancien, nouveau);
        }
    }

    if (!details.isEmpty()) {
        enregistrerAction(ActionType::MODIFICATION, produitNom, produitId, details);
    }
}

QString Historique::obtenirHistoriqueComplet() const
{
    QMutexLocker locker(&m_mutex);

    QString historique;
    historique += QString(80, '=') + "\n";
    historique += "               HISTORIQUE COMPLET DES PRODUITS\n";
    historique += QString(80, '=') + "\n\n";

    QFile file(m_fichierLog);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        historique += stream.readAll();
        file.close();
    } else {
        historique += "Aucun historique disponible.\n";
    }

    return historique;
}

bool Historique::exporterHistoriquePDF(const QString& cheminFichier)
{
    QString historique = obtenirHistoriqueComplet();

    QString html = QString(
                       "<!DOCTYPE html><html><head><meta charset='UTF-8'/>"
                       "<style>"
                       "body { font-family: 'Courier New', monospace; margin: 20px; }"
                       "h1 { color: #1E5A8E; text-align: center; }"
                       ".header { background-color: #0d2137; color: white; padding: 20px; text-align: center; }"
                       ".date { text-align: right; margin: 10px 0; color: gray; }"
                       ".content { background-color: #f5f5f5; padding: 15px; border: 1px solid #ddd; border-radius: 5px; }"
                       ".footer { margin-top: 30px; text-align: center; font-size: 10px; color: gray; }"
                       "</style>"
                       "</head><body>"
                       "<div class='header'>"
                       "<h1>PORT MANAGER PRO</h1>"
                       "<p>Historique complet des produits</p>"
                       "</div>"
                       "<div class='date'>Exporté le: %1</div>"
                       "<div class='content'><pre>%2</pre></div>"
                       "<div class='footer'>"
                       "<p>Port Manager Pro - Système de Gestion Maritime</p>"
                       "</div>"
                       "</body></html>"
                       ).arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm:ss")).arg(historique.toHtmlEscaped());

    QPrinter printer(QPrinter::ScreenResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(cheminFichier);
    printer.setPageOrientation(QPageLayout::Portrait);
    printer.setPageSize(QPageSize(QPageSize::A4));

    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);

    return true;
}

void Historique::viderHistorique()
{
    QMutexLocker locker(&m_mutex);
    m_historique.clear();

    QFile file(m_fichierLog);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << "Historique réinitialisé le " << getTimestamp() << "\n";
        file.close();
    }
}
