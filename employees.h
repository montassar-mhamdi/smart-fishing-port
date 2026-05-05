#ifndef EMPLOYEES_H
#define EMPLOYEES_H

#include <QMainWindow>
#include <QList>
#include <QString>
#include <QByteArray>
#include <QPixmap>
#include <QRandomGenerator>
#include <QPainter>
#include "bateaux.h"
#include "gpecheurs.h"
#include "quais.h"
#include "produits.h"
#include "finances.h"   // ← NEW

QT_BEGIN_NAMESPACE
namespace Ui { class employees; }
QT_END_NAMESPACE

struct Employe {
    int     id;
    QString nom;
    QString dateNaissance;
    QString cin;
    QString poste;
    QString statut;
    QString telephone;
    QString adresse;
    double  salaire;
    int     idTrans;
};

class employees : public QMainWindow
{
    Q_OBJECT

public:
    employees(QWidget *parent = nullptr);
    ~employees();

private slots:
    // ── Page navigation ────────────────────────────────────────────────
    void showLogin();
    void showPasswordRecovery();
    void showMainPage();
    void showCreateAccount();           // ← NOUVEAU
    void showBateauxPage();
    void showPecheursPage();
    void showQuaisPage();
    void showProduitsPage();
    void showFinancesPage();        // ← NEW

    // ── Auth ───────────────────────────────────────────────────────────
    void onRefreshCaptchaClicked();
    void onConnexionClicked();
    void onMotDePasseOublieClicked();
    void onVerifierReponsesClicked();
    void onRetourLoginClicked();
    void onDeconnexionClicked();
    void onEmpreinteClicked();

    // ── Création de compte ─────────────────────────────────────────
    void onCreerComptePageClicked();    // ouvre la page
    void onSaveNewAccountClicked();     // enregistre
    void onRetourLoginFromCreateClicked(); // retour login

    // ── Employee CRUD ──────────────────────────────────────────────────
    void onAjouterClicked();
    void onModifierClicked();
    void onSupprimerClicked();
    void onEmployeSelected();

    // ── Search / filter ────────────────────────────────────────────────
    void onRechercheChanged(const QString &text);
    void onTriChanged(int index);
    void onResetFiltres();

    // ── Export / stats ─────────────────────────────────────────────────
    void onExporterClicked();
    void onStatistiquesClicked();

private:
    Ui::employees *ui;

    // Page controllers
    bateaux   *bateauxController;
    GPecheurs *pecheursController;
    quais     *quaisController;
    produits  *produitsController;
    finances  *financesController;  // ← NEW

    QList<Employe> employesList;
    QString currentRole;
    int currentEmployeeId = -1;
    int nextEmployeeId    = 1;
    QString captchaCode;

    void setupConnections();
    void switchToAddMode();
    void switchToEditMode();
    void loadEmployeesFromDB();
    void loadEmployeesToTable();
    void updateStatistics();
    void updateDateInfo();
    void clearAddForm();
    void clearCreateAccountForm();      // ← NOUVEAU
    void generateCaptcha();
    bool verifyCaptcha();

    // ── Fingerprint (stub) ─────────────────────────────────────────────
    QByteArray scannerEmpreinte();
    bool verifierEmpreinte(const QByteArray &templateData,
                           QString &cin, QString &role);

    // ── Module access control ──────────────────────────────────────────
    void lockNavigationToModule(const QString &module);
};

#endif // EMPLOYEES_H
