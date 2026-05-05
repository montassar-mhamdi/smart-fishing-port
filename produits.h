#ifndef PRODUITS_H
#define PRODUITS_H

#include <QObject>
#include <QWidget>
#include <QDialog>
#include <QSqlRecord>
#include <QVector>
#include <QList>
#include <QTableWidget>
#include <QtCharts/QChartView>
#include <QPropertyAnimation>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTextEdit>
#include <QComboBox>
#include <QPushButton>

class Rapport;
class StatistiquesDialog;

// Forward-declare the Ui class generated from the merged employees.ui.
// produits.cpp will include ui_employees.h directly.
QT_BEGIN_NAMESPACE
namespace Ui { class employees; }
QT_END_NAMESPACE

// ---------------------------------------------------------------------------
// Produit data struct (used by StatistiquesDialog)
// ---------------------------------------------------------------------------
struct Produit {
    QString nom;
    QString categorie;
    double  prixUnitaire;
    double  stockDisponible;
    QString statut;
};

// ---------------------------------------------------------------------------
// produits — page controller for page_produits inside the stacked widget.
//
// Construction: produits(ui->page_produits, ui, this)
//   • page   — the QWidget* page from the stacked widget (used as dialog parent)
//   • mainUi — pointer to the already-set-up Ui::employees object; all widget
//              access goes through mainUi->widget_pr (the _pr-suffixed names)
// ---------------------------------------------------------------------------
class produits : public QObject
{
    Q_OBJECT

public:
    explicit produits(QWidget *page, Ui::employees *mainUi, QObject *parent = nullptr);
    ~produits();

    // Called by employees::showProduitsPage() every time the user navigates here.
    void loadData();

public slots:
    void onAjouterClicked();
    void onModifierClicked();
    void onSupprimerClicked();
    void onAnnulerClicked();
    void onProduitSelected();
    void onRechercheChanged(const QString &text);
    void onTriChanged(int index);
    void onResetFiltres();
    void onExporterClicked();
    void onStatistiquesClicked();
    void onClassementRentabiliteClicked();
    void onArchivageAutomatiqueClicked();
    void onVoirArchiveClicked();
    void onPredictionAPI();
    void onApiReplyFinished(QNetworkReply *reply);

private:
    Ui::employees *ui;      // shared reference — NOT owned here
    QWidget       *m_page;  // page_produits widget, used as parent for dialogs
    int            currentProduitId;
    bool           m_isSelecting;
    Rapport       *m_rapport;

    // Prediction / AI members
    QNetworkAccessManager *m_networkManager;
    QDialog               *m_predictionDialog;
    QTextEdit             *m_predictionTextEdit;
    QPushButton           *m_predictButton;
    QComboBox             *m_productComboBox;
    QLabel                *m_statusLabel;

    void setupConnections();
    void setupAIPrediction();
    void afficherFenetrePrediction();
    void switchToAddMode();
    void switchToEditMode();
    void clearAddForm();
    void refreshTable(const QString &orderBy = "");
    void updateStatistics();
    void updateDateInfo();
    bool validateForm();
    void genererRapportAutomatique();
    void afficherClassementRentabilite();
    void archiverProduitsAnciens();
    void creerTableArchive();
    bool deplacerVersArchive(int produitId, const QString &raison);
    void afficherHistoriqueArchive();
    void exporterHistoriquePDF(QTableWidget *table);
    QString genererTemplateHTML(const QString &title, const QString &subtitle,
                                const QString &content, const QString &date,
                                const QString &ref);
};

// ===========================================================================
// PriceRangeWidget — animated price-range bar (standalone, no UI dependency)
// ===========================================================================
class PriceRangeWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double markerPos READ markerPos WRITE setMarkerPos)
public:
    explicit PriceRangeWidget(QWidget *parent = nullptr);
    void setMinPrice(double min);
    void setMaxPrice(double max);
    void setAvgPrice(double avg);
    void setMarkerPos(double pos);
    double markerPos() const { return m_markerPos; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double m_minPrice, m_maxPrice, m_avgPrice, m_markerPos;
    QPropertyAnimation *m_animation;
};

// ===========================================================================
// StockBarWidget — animated horizontal stock bar (standalone)
// ===========================================================================
class StockBarWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double barWidth READ barWidth WRITE setBarWidth)
public:
    explicit StockBarWidget(const QSqlRecord &produit, double maxStock,
                            QWidget *parent = nullptr);
    void   setBarWidth(double width);
    double barWidth() const { return m_barWidth; }
    void   animateBar();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QSqlRecord          m_produit;
    double              m_maxStock, m_barWidth;
    QPropertyAnimation *m_animation;
};

// ===========================================================================
// StatistiquesDialog — full statistics popup (standalone, no UI dependency)
// ===========================================================================
class StatistiquesDialog : public QDialog
{
    Q_OBJECT
public:
    explicit StatistiquesDialog(const QList<QSqlRecord> &produitsList,
                                QWidget *parent = nullptr);
    ~StatistiquesDialog();

private:
    void     calculateStatistics();
    void     setupUI();
    QWidget *createHeader();
    QWidget *createKPICards();
    QWidget *createChartsSection();
    QWidget *createHorizontalBarsSection();
    QWidget *createCloseButton();
    QFrame  *createKPICard(const QString &title, const QString &value);
    QColor   getStatusColor(const QString &statut);
    QString  getStatusColorHex(const QString &statut);
    QWidget *createStockBarsSection();
    QWidget *createPriceAnalysisSection();
    QWidget *createValueBarsSection();

    QVector<Produit> m_produits;
    int    m_totalProduits;
    double m_stockTotal, m_valeurTotale, m_prixMoyen;
    int    m_disponibles, m_enAttente, m_epuises;
    double m_prixMin, m_prixMax;
    QWidget    *m_centralWidget;
    QVBoxLayout *m_mainLayout;
};

#endif // PRODUITS_H
