#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <QString>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QMutex>
#include <QMap>

enum class ActionType {
    CREATION,
    MODIFICATION,
    SUPPRESSION,
    ARCHIVAGE,
    RESTAURATION
};

class Historique {
public:
    static Historique& getInstance();

    void enregistrerAction(ActionType action, const QString& produitNom,
                           int produitId, const QString& details = "");

    void enregistrerModification(int produitId, const QString& produitNom,
                                 const QMap<QString, QString>& anciennesValeurs,
                                 const QMap<QString, QString>& nouvellesValeurs);

    QString obtenirHistoriqueComplet() const;
    bool exporterHistoriquePDF(const QString& cheminFichier);
    void viderHistorique();

private:
    Historique();
    ~Historique();

    QString actionToString(ActionType action) const;
    QString getTimestamp() const;

    QList<QString> m_historique;
    mutable QMutex m_mutex;
    QString m_fichierLog;
};

#endif // HISTORIQUE_H
