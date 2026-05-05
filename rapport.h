#ifndef RAPPORT_H
#define RAPPORT_H

#include <QString>
#include <QVector>
#include <QList>
#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QPainter>
#include <QPageSize>
#include <QColor>

struct ProduitData {
    int id;
    QString nom;
    QString categorie;
    double prix;
    double stock;
    QString origine;
    QString statut;
    QDateTime dateAjout;
};

class Rapport : public QObject
{
    Q_OBJECT

public:
    explicit Rapport(QObject *parent = nullptr);
    
    // Générer le rapport PDF complet
    bool genererRapportPDF(const QString &cheminFichier = "");
    
    // Obtenir le chemin par défaut
    static QString obtenirCheminRapportDefaut();
    
private:
    QVector<ProduitData> m_produits;
    QDateTime m_dateGeneration;
    QString m_utilisateur;
    QString m_dsn;
    QString m_cheminFichier;
    QString m_reference;
    
    // Charger les données depuis la BD
    bool chargerDonneesProduits();
    
    // Calculer les KPI
    struct KPI {
        int totalProduits;
        int produitsDisponibles;
        int produitsEnAttente;
        int produitsEpuises;
        double stockTotalKg;
        double valeurTotaleTND;
    };
    KPI calculerKPI();
    
    // Génération des sections du rapport
    void dessinerEnTete(QPainter &painter, int &yPos, const QPageSize &pageSize);
    void dessinerSectionKPI(QPainter &painter, int &yPos, const KPI &kpi, const QPageSize &pageSize);
    void dessinerTableauProduits(QPainter &painter, int &yPos, const QPageSize &pageSize);
    void dessinerResumRecapitulatif(QPainter &painter, int &yPos, const KPI &kpi, const QPageSize &pageSize);
    void dessinerMentionsLegales(QPainter &painter, const QPageSize &pageSize);
    
    // Utilitaires
    QColor obtenirCouleurStatut(const QString &statut);
    QString formaterStatut(const QString &statut);
};

#endif // RAPPORT_H
