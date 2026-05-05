#include "rapport.h"
#include <QPrinter>
#include <QPainter>
#include <QPageSize>
#include <QPageLayout>
#include <QMarginsF>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>
#include <QDateTime>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDir>
#include <iomanip>
#include <sstream>

Rapport::Rapport(QObject *parent)
    : QObject(parent),
      m_dateGeneration(QDateTime::currentDateTime()),
      m_utilisateur("TASSNIME"),
      m_dsn("tajriba"),
      m_cheminFichier("")
{
    // Générer une référence unique
    QString timestamp = m_dateGeneration.toString("yyyyMMdd_hhmmss");
    m_reference = QString("RPT-PROD-%1").arg(timestamp);
}

QString Rapport::obtenirCheminRapportDefaut()
{
    QString documentsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString dossierRapports = documentsPath + "/Rapports_Produits";
    
    QDir dir(dossierRapports);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    return dossierRapports + QString("/Rapport_Produits_%1.pdf").arg(timestamp);
}

bool Rapport::chargerDonneesProduits()
{
    m_produits.clear();
    
    QSqlQuery query;
    query.prepare("SELECT id, nom, categorie, prix_unitaire, stock, origine, statut, date_ajout "
                  "FROM produits "
                  "ORDER BY date_ajout DESC");
    
    if (!query.exec()) {
        qDebug() << "Erreur SELECT produits:" << query.lastError().text();
        return false;
    }
    
    while (query.next()) {
        ProduitData p;
        p.id         = query.value("id").toInt();
        p.nom        = query.value("nom").toString();
        p.categorie  = query.value("categorie").toString();
        p.prix       = query.value("prix_unitaire").toDouble();
        p.stock      = query.value("stock").toDouble();
        p.origine    = query.value("origine").toString();
        p.statut     = query.value("statut").toString();
        p.dateAjout  = query.value("date_ajout").toDateTime();
        
        m_produits.append(p);
    }
    
    return true;
}

Rapport::KPI Rapport::calculerKPI()
{
    KPI kpi;
    kpi.totalProduits = 0;
    kpi.produitsDisponibles = 0;
    kpi.produitsEnAttente = 0;
    kpi.produitsEpuises = 0;
    kpi.stockTotalKg = 0.0;
    kpi.valeurTotaleTND = 0.0;
    
    for (const auto &produit : m_produits) {
        kpi.totalProduits++;
        kpi.stockTotalKg += produit.stock;
        kpi.valeurTotaleTND += (produit.prix * produit.stock);
        
        if (produit.statut.toLower() == "disponible") {
            kpi.produitsDisponibles++;
        } else if (produit.statut.toLower() == "en attente") {
            kpi.produitsEnAttente++;
        } else if (produit.statut.toLower() == "épuisé") {
            kpi.produitsEpuises++;
        }
    }
    
    return kpi;
}

QColor Rapport::obtenirCouleurStatut(const QString &statut)
{
    QString s = statut.toLower();
    if (s == "disponible") return QColor(39, 174, 96);      // Vert
    if (s == "en attente") return QColor(241, 196, 15);     // Orange
    if (s == "épuisé") return QColor(231, 76, 60);          // Rouge
    return QColor(52, 152, 219);                            // Bleu par défaut
}

QString Rapport::formaterStatut(const QString &statut)
{
    return statut;
}

void Rapport::dessinerEnTete(QPainter &painter, int &yPos, const QPageSize &pageSize)
{
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Dimensions de base
    int margeGauche = 30;
    int margeHaut = 30;
    int largeur = pageSize.size(QPageSize::Millimeter).width() * 3.78 - 60;  // Convertir mm en pixels
    
    // Fond en-tête
    painter.fillRect(margeGauche, margeHaut, largeur, 100, QColor(241, 245, 250));
    painter.drawLine(margeGauche, margeHaut + 100, margeGauche + largeur, margeHaut + 100);
    
    // Logo/Ancre (texte stylisé)
    painter.setFont(QFont("Arial", 24, QFont::Bold));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(margeGauche + 20, margeHaut + 20, "⚓ PORT MANAGER PRO");
    
    // Titre du rapport
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(margeGauche + 20, margeHaut + 50, "RAPPORT DE GESTION DES PRODUITS");
    
    // Informations de l'en-tête (colonne droite)
    painter.setFont(QFont("Arial", 8));
    painter.setPen(QColor(100, 100, 100));
    
    int colDroit = margeGauche + largeur - 200;
    painter.drawText(colDroit, margeHaut + 20, "Réf. : " + m_reference);
    painter.drawText(colDroit, margeHaut + 35, "Date : " + m_dateGeneration.toString("dd/MM/yyyy"));
    painter.drawText(colDroit, margeHaut + 50, "Heure : " + m_dateGeneration.toString("hh:mm:ss"));
    painter.drawText(colDroit, margeHaut + 65, "Utilisateur : " + m_utilisateur);
    painter.drawText(colDroit, margeHaut + 80, "DSN : " + m_dsn);
    
    yPos = margeHaut + 120;
}

void Rapport::dessinerSectionKPI(QPainter &painter, int &yPos, const KPI &kpi, const QPageSize &pageSize)
{
    int margeGauche = 30;
    int largeur = pageSize.size(QPageSize::Millimeter).width() * 3.78 - 60;
    int hauteurKPI = 80;
    int espacementKPI = 10;
    int largeurKPI = (largeur - (3 * espacementKPI)) / 4;
    
    // Titre de section
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(margeGauche, yPos, "INDICATEURS CLÉS (KPI)");
    yPos += 25;
    
    // Fonction lambda pour dessiner une boîte KPI
    auto dessinerBoxeKPI = [&](int x, int y, const QString &titre, const QString &valeur, const QColor &couleur) {
        // Boîte de fond
        painter.fillRect(x, y, largeurKPI, hauteurKPI, QColor(245, 245, 245));
        painter.drawRect(x, y, largeurKPI, hauteurKPI);
        
        // Ligne de couleur en haut
        painter.fillRect(x, y, largeurKPI, 4, couleur);
        
        // Titre
        painter.setFont(QFont("Arial", 8));
        painter.setPen(QColor(100, 100, 100));
        painter.drawText(x + 10, y + 20, titre);
        
        // Valeur
        painter.setFont(QFont("Arial", 20, QFont::Bold));
        painter.setPen(couleur);
        painter.drawText(x + 10, y + 55, valeur);
    };
    
    // Dessiner les 4 boîtes KPI
    int y = yPos;
    dessinerBoxeKPI(margeGauche, y, "Total Produits", QString::number(kpi.totalProduits), QColor(52, 152, 219));
    dessinerBoxeKPI(margeGauche + largeurKPI + espacementKPI, y, "Disponibles", QString::number(kpi.produitsDisponibles), QColor(39, 174, 96));
    dessinerBoxeKPI(margeGauche + 2*(largeurKPI + espacementKPI), y, "En Attente", QString::number(kpi.produitsEnAttente), QColor(241, 196, 15));
    dessinerBoxeKPI(margeGauche + 3*(largeurKPI + espacementKPI), y, "Épuisés", QString::number(kpi.produitsEpuises), QColor(231, 76, 60));
    
    yPos += hauteurKPI + 25;
}

void Rapport::dessinerTableauProduits(QPainter &painter, int &yPos, const QPageSize &pageSize)
{
    int margeGauche = 30;
    int largeur = pageSize.size(QPageSize::Millimeter).width() * 3.78 - 60;
    int hauteurLigne = 20;
    int hauteurEnTete = 25;
    
    // Titre de section
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(margeGauche, yPos, "TABLEAU DES PRODUITS");
    yPos += 25;
    
    // En-têtes du tableau
    QStringList entetes = {"ID", "Nom", "Catégorie", "Prix (TND/kg)", "Stock (kg)", "Origine", "Statut"};
    QVector<int> largeurs = {30, 90, 70, 70, 70, 70, 70};
    
    painter.setFont(QFont("Arial", 8, QFont::Bold));
    painter.setPen(Qt::white);
    painter.fillRect(margeGauche, yPos, largeur, hauteurEnTete, QColor(52, 73, 94));
    
    int xPos = margeGauche;
    for (int i = 0; i < entetes.size(); ++i) {
        painter.drawText(xPos + 5, yPos + 15, entetes[i]);
        xPos += largeurs[i];
    }
    
    yPos += hauteurEnTete;
    
    // Lignes de données
    painter.setFont(QFont("Arial", 7));
    int ligneCourante = 0;
    
    for (const auto &produit : m_produits) {
        if (ligneCourante % 2 == 0) {
            painter.fillRect(margeGauche, yPos, largeur, hauteurLigne, QColor(245, 245, 245));
        }
        painter.drawRect(margeGauche, yPos, largeur, hauteurLigne);
        
        painter.setPen(QColor(50, 50, 50));
        xPos = margeGauche;
        
        // ID
        painter.drawText(xPos + 5, yPos + 14, QString::number(produit.id));
        xPos += largeurs[0];
        
        // Nom
        painter.drawText(xPos + 5, yPos + 14, produit.nom);
        xPos += largeurs[1];
        
        // Catégorie
        painter.drawText(xPos + 5, yPos + 14, produit.categorie);
        xPos += largeurs[2];
        
        // Prix
        painter.drawText(xPos + 5, yPos + 14, QString::number(produit.prix, 'f', 2));
        xPos += largeurs[3];
        
        // Stock
        painter.drawText(xPos + 5, yPos + 14, QString::number(produit.stock, 'f', 2));
        xPos += largeurs[4];
        
        // Origine
        painter.drawText(xPos + 5, yPos + 14, produit.origine);
        xPos += largeurs[5];
        
        // Statut avec badge coloré
        QString statut = formaterStatut(produit.statut);
        QColor couleurStatut = obtenirCouleurStatut(produit.statut);
        painter.fillRect(xPos + 5, yPos + 4, largeurs[6] - 10, hauteurLigne - 8, couleurStatut.lighter(120));
        painter.drawRect(xPos + 5, yPos + 4, largeurs[6] - 10, hauteurLigne - 8);
        painter.setPen(couleurStatut);
        painter.drawText(xPos + 10, yPos + 14, statut);
        
        yPos += hauteurLigne;
        ligneCourante++;
        
        // Vérifier si on doit passer à une nouvelle page
        if (yPos > 250) {
            painter.drawText(30, 280, "... (voir page suivante)");
            break;
        }
    }
    
    yPos += 15;
}

void Rapport::dessinerResumRecapitulatif(QPainter &painter, int &yPos, const KPI &kpi, const QPageSize &pageSize)
{
    int margeGauche = 30;
    int largeur = pageSize.size(QPageSize::Millimeter).width() * 3.78 - 60;
    
    // Titre
    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(margeGauche, yPos, "RÉSUMÉ RÉCAPITULATIF");
    yPos += 20;
    
    // Boîte récapitulatif
    painter.fillRect(margeGauche, yPos, largeur, 60, QColor(240, 250, 240));
    painter.drawRect(margeGauche, yPos, largeur, 60);
    
    // Contenu du résumé
    painter.setFont(QFont("Arial", 9));
    painter.setPen(QColor(50, 50, 50));
    
    int xPos = margeGauche + 15;
    int texteY = yPos + 15;
    
    painter.drawText(xPos, texteY, QString("Stock Total : %1 kg  |  Valeur Totale : %2 TND  |  Enregistrements : %3")
                    .arg(QString::number(kpi.stockTotalKg, 'f', 2),
                         QString::number(kpi.valeurTotaleTND, 'f', 2),
                         QString::number(kpi.totalProduits)));
    
    painter.drawText(xPos, texteY + 20, QString("Généralement le : %1 à %2  |  Base de données : %3  |  Système : Oracle ODBC")
                    .arg(m_dateGeneration.toString("dd/MM/yyyy"),
                         m_dateGeneration.toString("hh:mm:ss"),
                         m_dsn));
    
    painter.drawText(xPos, texteY + 40, QString("Généré automatiquement par le système"));
    
    yPos += 80;
}

void Rapport::dessinerMentionsLegales(QPainter &painter, const QPageSize &pageSize)
{
    int margeGauche = 30;
    int margeBas = 20;
    int hauteurPage = pageSize.size(QPageSize::Millimeter).height() * 3.78;
    int largeur = pageSize.size(QPageSize::Millimeter).width() * 3.78 - 60;
    
    // Pied de page
    painter.setPen(QColor(150, 150, 150));
    painter.drawLine(margeGauche, hauteurPage - 50, margeGauche + largeur, hauteurPage - 50);
    
    painter.setFont(QFont("Arial", 7));
    painter.setPen(QColor(100, 100, 100));
    
    // Mentions légales
    painter.drawText(margeGauche, hauteurPage - 35, "CONFIDENTIEL — Usage interne uniquement | Droits réservés © 2025 Port Manager Pro");
    painter.drawText(margeGauche, hauteurPage - 25, QString("Utilisateur : %1 | DSN : %2 | Référence : %3").arg(m_utilisateur, m_dsn, m_reference));
    painter.drawText(margeGauche, hauteurPage - 15, QString("Généré : %1").arg(m_dateGeneration.toString("dd/MM/yyyy hh:mm:ss")));
    
    // Numéro de page
    painter.setPen(QColor(80, 80, 80));
    painter.setFont(QFont("Arial", 8));
    painter.drawText(margeGauche + largeur - 100, hauteurPage - 15, "Page 1 / 1");
}

bool Rapport::genererRapportPDF(const QString &cheminFichier)
{
    // Charger les données
    if (!chargerDonneesProduits()) {
        qDebug() << "Erreur : impossible de charger les produits";
        return false;
    }
    
    // Définir le chemin du fichier
    if (cheminFichier.isEmpty()) {
        m_cheminFichier = obtenirCheminRapportDefaut();
    } else {
        m_cheminFichier = cheminFichier;
    }
    
    // Créer l'imprimante et le painter
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(m_cheminFichier);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);
    
    QPainter painter;
    if (!painter.begin(&printer)) {
        qDebug() << "Erreur : impossible de créer le peintre";
        return false;
    }
    
    int yPos = 0;
    QPageSize pageSize(QPageSize::A4);
    
    // Calculer les KPI
    KPI kpi = calculerKPI();
    
    // Dessiner les sections
    dessinerEnTete(painter, yPos, pageSize);
    dessinerSectionKPI(painter, yPos, kpi, pageSize);
    dessinerTableauProduits(painter, yPos, pageSize);
    dessinerResumRecapitulatif(painter, yPos, kpi, pageSize);
    dessinerMentionsLegales(painter, pageSize);
    
    painter.end();
    
    qDebug() << "Rapport généré avec succès :" << m_cheminFichier;
    return true;
}
