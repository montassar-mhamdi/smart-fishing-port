#ifndef GPECHEURS_H
#define GPECHEURS_H
#include <QTimer>
#include <QMap>
#include <QDateTime>
#include "smsservice.h"
#include <QObject>
#include <QWidget>
#include <QDate>
#include <QString>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QGroupBox>
#include <QDateEdit>
#include <QLabel>
#include <QHBoxLayout>
#include "faceauthdialog.h"
#include "faceenrolldialog.h"
#include "weatheralertdialog.h"
class GPecheurs : public QObject
{
    Q_OBJECT

public:
    // Takes the already-existing page_pecheurs widget from the merged stacked widget.
    explicit GPecheurs(QWidget *page, QObject *parent = nullptr);

public slots:
    // Called by employees when switching to page_pecheurs to refresh data.
    void loadData();

private slots:
    // ── CRUD ────────────────────────────────────────────────────────────────
    void onTableSelectionChanged();
    void onEnregistrerClicked();
    void onRenouvelerClicked();
    void onSupprimerClicked();
    void onAnnulerClicked();

    // ── Face recognition ────────────────────────────────────────────────────
    void onFaceAuthClicked();
    void onFaceGranted(int fishermanId);
    void onFaceEnrollClicked();

    // ── Search / sort / tools ───────────────────────────────────────────────
    void onSearchChanged(const QString &text);
    void onSortChanged(int index);
    void onResetFiltres();
    void onExporterClicked();
    void onStatistiquesClicked();
    void onCountdownTick();

    void onArduinoScenarioClicked();

    bool validateForm();
    void highlightError(QLineEdit *field, const QString &msg);
    void clearHighlights();

    void onWeatherAlertClicked();

private:
    enum class PanelMode { ADD, EDIT };

    QWidget       *m_page;              // pointer to page_pecheurs
    PanelMode      m_mode;
    int            m_currentEditingRow;
    QString        m_sortClause;
    QString        m_searchText;
    QPushButton *pushButton_weather_alert;
    // ── Countdown ──────────────────────────────────────────────────────────
    QTimer      *m_countdownTimer;
    SmsService  *m_sms;
    QMap<int, QDateTime> m_countdownMap; // fishermanId → departure time
    // ── Widget handles (resolved via findChild in constructor) ────────────
    QTableWidget  *tableWidget_pecheurs;
    QLineEdit     *lineEdit_nom_ajout;
    QLineEdit     *lineEdit_prenom_ajout;
    QLineEdit     *lineEdit_cin_ajout;
    QLineEdit     *lineEdit_telephone_ajout;
    QLineEdit     *lineEdit_licence_ajout;
    QDateEdit     *dateEdit_expiration_ajout;
    QComboBox     *comboBox_statut_ajout;
    QGroupBox     *groupBox_ajout;
    QPushButton   *pushButton_ajouter;
    QPushButton   *pushButton_renouveler;
    QPushButton   *pushButton_supprimer;
    QPushButton   *pushButton_modifier;
    QPushButton   *pushButton_enroll_face;
    QLineEdit     *lineEdit_recherche;
    QComboBox     *comboBox_tri;
    QPushButton   *pushButton_reset_filtres;
    QPushButton   *pushButton_exporter;
    QPushButton   *pushButton_statistiques;
    QPushButton   *pushButton_face_auth;
    QPushButton   *pushButton_arduino_scenario;
    QLabel        *label_total_count;
    QLabel        *label_actifs_count;
    QLabel        *label_expire_count;
    QLabel        *label_expired_count;

    // ── Helpers ────────────────────────────────────────────────────────────
    void switchToAddMode();
    void switchToEditMode(int row);
    void updatePanelStyle();
    void loadPecheursFromDB();
    void filterTableRows();
    void updateStatCards();
};

#endif // GPECHEURS_H
