#ifndef BATEAUX_H
#define BATEAUX_H

#include <QObject>
#include <QWidget>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QDate>
#include <QSqlQuery>
#include <QSqlError>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QStackedWidget>
#include <QListWidget>
#include <QTextEdit>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QTimer>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QEvent>
#include <QDoubleSpinBox>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QProcess>
#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>

#include "arduino.h"

// ─────────────────────────────────────────────────────────
//  Data struct
// ─────────────────────────────────────────────────────────
struct Bateau {
    int     id = -1;
    QString nom;
    QString type;
    double  capacite = 0.0;
    double  poids = 0.0;
    QString checklistEtat;
    QString proprietaire;
    QDate   dateAcquisition;
    QString statut;

    // Champs IA
    double temperatureMoteur = 0.0;
    double pressionHuile = 0.0;
    int    nbMaintenances = 0;
    QDate  dateDerniereMaintenance;
};

// ─────────────────────────────────────────────────────────
//  bateaux – manages the page_bateaux content inside the
//  merged employees UI. It receives the root QWidget of
//  that page and finds all children by name.
// ─────────────────────────────────────────────────────────
class bateaux : public QObject
{
    Q_OBJECT

public:
    // page  – pointer to ui->page_bateaux from employees
    // parent – QObject parent for memory management
    explicit bateaux(QWidget *page, QObject *parent = nullptr);
    ~bateaux() = default;

    bool eventFilter(QObject *obj, QEvent *event) override;

    // Called by employees when switching to the bateaux page
    void afficherStatusChecklist();

    // Arduino weight measurement
    void onMesurerPoidsClicked();

private slots:
    void switchToAddMode();
    void switchToEditMode();
    void onStatutChanged();
    void onAjouterClicked();
    void onSupprimerClicked();
    void onAnnulerClicked();
    void onRowSelected();
    void onRechercheChanged(const QString &text);
    void onTriChanged(int index);
    void onResetFiltres();
    void onExporterClicked();
    void onStatistiquesClicked();
    void onPredictionClicked();
    void onChecklistClicked();
    void retourAuTableau();
    void ouvrirChecklistPourBateau(int bateauId, const QString &bateauNom);
    void ouvrirPredictionPourBateau(int bateauId, const QString &bateauNom);

public slots:
    void verifierChecklistIncomplete();

private:
    // ── Root page widget ──────────────────────────────────
    QWidget *m_page = nullptr;

    // ── Status bar MainWindow ─────────────────────────────
    QStatusBar *m_statusBar = nullptr;

    // ── Arduino ───────────────────────────────────────────
    Arduino *m_arduino = nullptr;

    // ── Form widgets ──────────────────────────────────────
    QGroupBox      *m_groupBoxAjout = nullptr;
    QLineEdit      *m_lineEditNom = nullptr;
    QComboBox      *m_comboType = nullptr;
    QLineEdit      *m_lineEditCapacite = nullptr;
    QLineEdit      *m_lineEditPoids = nullptr;
    QDateTimeEdit  *m_dateEditAcquisition = nullptr;
    QComboBox      *m_comboStatut = nullptr;
    QDoubleSpinBox *m_spinTemperature = nullptr;
    QDoubleSpinBox *m_spinPression = nullptr;
    QPushButton    *m_btnAjouter = nullptr;
    QPushButton    *m_btnSupprimer = nullptr;
    QPushButton    *m_btnAnnuler = nullptr;

    // ── Table & search ────────────────────────────────────
    QGroupBox    *m_groupBoxListe = nullptr;
    QTableWidget *m_tableWidget = nullptr;
    QLineEdit    *m_lineEditRecherche = nullptr;
    QComboBox    *m_comboTri = nullptr;
    QPushButton  *m_btnResetFiltres = nullptr;

    // ── Stats labels ──────────────────────────────────────
    QLabel *m_labelTotalCount = nullptr;
    QLabel *m_labelActifsCount = nullptr;
    QLabel *m_labelEnMerCount = nullptr;
    QLabel *m_labelMaintenanceCount = nullptr;

    // ── Export / stats buttons ────────────────────────────
    QPushButton *m_btnExporter = nullptr;
    QPushButton *m_btnStatistiques = nullptr;

    // ── Header ────────────────────────────────────────────
    QLabel *m_labelDateInfo = nullptr;

    // ── Inner stacked widget (checklist / prediction) ─────
    QStackedWidget *m_stackedWidgetMetiers = nullptr;

    // ── Checklist widgets ─────────────────────────────────
    QLabel       *m_labelChecklistTitre = nullptr;
    QListWidget  *m_listWidgetChecklist = nullptr;
    QPushButton  *m_btnChecklistToutCocher = nullptr;
    QPushButton  *m_btnChecklistRetour = nullptr;

    // ── Prediction widgets ────────────────────────────────
    QLabel        *m_labelPredictionTitre = nullptr;
    QProgressBar  *m_progressBarRisque = nullptr;
    QGraphicsView *m_graphicsViewPrediction = nullptr;
    QTextEdit     *m_textEditFacteurs = nullptr;
    QPushButton   *m_btnPredictionRetour = nullptr;

    // ── State ─────────────────────────────────────────────
    QList<Bateau> bateauxList;
    int currentBateauId = -1;

    // ── Core helpers ──────────────────────────────────────
    void setupConnections();
    void loadToTable();
    void updateStats();
    void clearForm();
    void populateFormFromRow(int row);
    void echangerGroupBoxEtStackedWidget(bool afficherStacked);

    // ── Status bar ────────────────────────────────────────
    void updateStatusBar(const QString &message, int timeout = 0);

    // ── Checklist fichiers JSON + Python ──────────────────
    QString dossierChecklists() const;
    QString fichierChecklistBateau(int bateauId) const;

    QJsonObject lireChecklistFichier(int bateauId) const;
    bool sauvegarderChecklistFichier(int bateauId, const QJsonObject &root);

    void sauvegarderEtatChecklist(int bateauId, int index, bool checked);
    void chargerChecklistDepuisFichier(int bateauId, const QString &bateauNom);

    // ── Prediction / IA ───────────────────────────────────
    int  calculerRisquePanne(const Bateau &b);
    void animerJaugeRisque(int valeurCible);

    Bateau      trouverBateauParId(int bateauId) const;
    QJsonObject executerPredictionIA(const Bateau &b);
    QJsonObject executerChecklistChatbot(const Bateau &b, const QString &riskLevel);
    QString     niveauRisqueDepuisProbabilite(double probability) const;

    // ── DB / export helpers ───────────────────────────────
    void initialiserChecklistParDefaut(int bateauId);
    void ajouterMaintenance(int bateauId);
    void exporterVersPDF();

    // Helper: safely find a child widget and warn if not found
    template<typename T>
    T* findW(const QString &name) const {
        T *w = m_page->findChild<T*>(name);
        if (!w)
            qWarning("bateaux: widget '%s' not found in page_bateaux", qPrintable(name));
        return w;
    }
};

#endif // BATEAUX_H
