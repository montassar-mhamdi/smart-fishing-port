#include "employees.h"
#include "ui_employees.h"
#include "gpecheurs.h"
#include "quais.h"
#include "produits.h"
#include "finances.h"          // ← NEW
#include <QMessageBox>
#include <QDate>
#include <QDateTime>
#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QRandomGenerator>
#include <QPainter>
#include "connexion.h"

// ═══════════════════════════════════════════════════════════════════════
//  CONSTRUCTOR
// ═══════════════════════════════════════════════════════════════════════
employees::employees(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::employees)
    , bateauxController(nullptr)
    , pecheursController(nullptr)
    , quaisController(nullptr)
    , produitsController(nullptr)
    , financesController(nullptr)   // ← NEW
    , currentEmployeeId(-1)
    , nextEmployeeId(1)
{
    ui->setupUi(this);
    this->setMinimumSize(1100, 700);

    // ── Database connection ────────────────────────────────────────────
    Connexion *con = Connexion::getInstance();
    if (con->connectDB())
        QMessageBox::information(this, "Connexion", "Connected successfully!");
    else
        QMessageBox::critical(this, "Erreur", "Connection failed!");

    // ── Employee table setup ───────────────────────────────────────────
    ui->tableWidget_employes->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_employes->verticalHeader()->setVisible(false);

    QDate today = QDate::currentDate();
    ui->dateEdit_date_naissance_ajout->setDate(today.addYears(-25));

    // ── Sub-page controllers ───────────────────────────────────────────
    // Each controller receives the pointer to its page inside the stacked
    // widget so it can act as parent for dialogs, plus the shared ui object
    // so it can access the already-created widgets without a second setupUi.

    bateauxController  = new bateaux(ui->page_bateaux, this);
    pecheursController = new GPecheurs(ui->page_pecheurs, this);
    quaisController    = new quais(ui->page_quais, ui, this);
    produitsController = new produits(ui->page_produits, ui, this);

    // ── Finances sub-page ──────────────────────────────────────────────
    // financesController is a plain QWidget subclass; it does NOT call
    // setupUi itself — its page already lives inside the stacked widget.
    financesController = new finances(this);            // ← NEW
    financesController->setPage(ui->page_finances);     // ← NEW

    // ── Wire everything up ─────────────────────────────────────────────
    setupConnections();

    // ── Initial state ──────────────────────────────────────────────────
    loadEmployeesFromDB();
    updateStatistics();
    switchToAddMode();
    showLogin();
}

employees::~employees()
{
    delete ui;
}

// ═══════════════════════════════════════════════════════════════════════
//  CONNECTIONS
// ═══════════════════════════════════════════════════════════════════════
void employees::setupConnections()
{
    // ── Login page ─────────────────────────────────────────────────────
    connect(ui->pushButton_connexion,           &QPushButton::clicked,
            this, &employees::onConnexionClicked);
    connect(ui->pushButton_empreinte,           &QPushButton::clicked,
            this, &employees::onEmpreinteClicked);
    connect(ui->pushButton_mot_de_passe_oublie, &QPushButton::clicked,
            this, &employees::onMotDePasseOublieClicked);
    connect(ui->lineEdit_password_login,        &QLineEdit::returnPressed,
            this, &employees::onConnexionClicked);

    // Bouton "Créer un compte" sur la page login
    connect(ui->pushButton_creer_compte, &QPushButton::clicked,
            this, &employees::onCreerComptePageClicked);

    // ── Create Account ─────────────────────────────────────────────
    connect(ui->pushButton_save_account, &QPushButton::clicked,
            this, &employees::onSaveNewAccountClicked);
    connect(ui->pushButton_retour_login_create, &QPushButton::clicked,
            this, &employees::onRetourLoginFromCreateClicked);
    connect(ui->pushButton_refresh_captcha, &QPushButton::clicked,
            this, &employees::onRefreshCaptchaClicked);

    // ── Recovery page ──────────────────────────────────────────────────
    connect(ui->pushButton_verifier_reponses, &QPushButton::clicked,
            this, &employees::onVerifierReponsesClicked);
    connect(ui->pushButton_retour_login,      &QPushButton::clicked,
            this, &employees::onRetourLoginClicked);

    // ── Main page header ───────────────────────────────────────────────
    connect(ui->pushButton_deconnexion, &QPushButton::clicked,
            this, &employees::onDeconnexionClicked);

    // ── Employee CRUD ──────────────────────────────────────────────────
    connect(ui->pushButton_ajouter,   &QPushButton::clicked,
            this, &employees::onAjouterClicked);
    connect(ui->pushButton_modifier,  &QPushButton::clicked,
            this, &employees::onModifierClicked);
    connect(ui->pushButton_supprimer, &QPushButton::clicked,
            this, &employees::onSupprimerClicked);
    connect(ui->pushButton_annuler,   &QPushButton::clicked,
            this, &employees::switchToAddMode);
    connect(ui->tableWidget_employes, &QTableWidget::itemSelectionChanged,
            this, &employees::onEmployeSelected);

    // ── Search / filter ────────────────────────────────────────────────
    connect(ui->lineEdit_recherche, &QLineEdit::textChanged,
            this, &employees::onRechercheChanged);
    connect(ui->comboBox_tri, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &employees::onTriChanged);
    connect(ui->pushButton_reset_filtres, &QPushButton::clicked,
            this, &employees::onResetFiltres);

    // ── Export / stats ─────────────────────────────────────────────────
    connect(ui->pushButton_exporter,     &QPushButton::clicked,
            this, &employees::onExporterClicked);
    connect(ui->pushButton_statistiques, &QPushButton::clicked,
            this, &employees::onStatistiquesClicked);

    // ══════════════════════════════════════════════════════════════════
    //  NAVIGATION — page_main nav bar
    // ══════════════════════════════════════════════════════════════════
    connect(ui->pushButton_nav_bateaux,   &QPushButton::clicked,
            this, &employees::showBateauxPage);
    connect(ui->pushButton_nav_employes,  &QPushButton::clicked,
            this, &employees::showMainPage);
    connect(ui->pushButton_nav_pecheurs,  &QPushButton::clicked,
            this, &employees::showPecheursPage);
    connect(ui->pushButton_nav_parkings,  &QPushButton::clicked,
            this, &employees::showQuaisPage);
    connect(ui->pushButton_nav_captures,  &QPushButton::clicked,
            this, &employees::showProduitsPage);
    connect(ui->pushButton_nav_factures,  &QPushButton::clicked,  // ← NEW
            this, &employees::showFinancesPage);

    // ══════════════════════════════════════════════════════════════════
    //  NAVIGATION — page_bateaux nav bar  (_b suffix)
    // ══════════════════════════════════════════════════════════════════
    connect(ui->pushButton_nav_employes_b, &QPushButton::clicked,
            this, &employees::showMainPage);
    connect(ui->pushButton_nav_bateaux_b,  &QPushButton::clicked,
            this, &employees::showBateauxPage);
    connect(ui->pushButton_nav_pecheurs_b, &QPushButton::clicked,
            this, &employees::showPecheursPage);
    connect(ui->pushButton_nav_parkings_b, &QPushButton::clicked,
            this, &employees::showQuaisPage);
    connect(ui->pushButton_nav_captures_b, &QPushButton::clicked,
            this, &employees::showProduitsPage);
    connect(ui->pushButton_nav_factures_b, &QPushButton::clicked,  // ← NEW
            this, &employees::showFinancesPage);

    // ══════════════════════════════════════════════════════════════════
    //  NAVIGATION — page_pecheurs nav bar  (_p suffix)
    // ══════════════════════════════════════════════════════════════════
    connect(ui->pushButton_nav_pecheurs_p, &QPushButton::clicked,
            this, &employees::showPecheursPage);
    connect(ui->pushButton_nav_employes_p, &QPushButton::clicked,
            this, &employees::showMainPage);
    connect(ui->pushButton_nav_bateaux_p,  &QPushButton::clicked,
            this, &employees::showBateauxPage);
    connect(ui->pushButton_nav_parkings_p, &QPushButton::clicked,
            this, &employees::showQuaisPage);
    connect(ui->pushButton_nav_captures_p, &QPushButton::clicked,
            this, &employees::showProduitsPage);
    connect(ui->pushButton_nav_factures_p, &QPushButton::clicked,  // ← NEW
            this, &employees::showFinancesPage);

    // ══════════════════════════════════════════════════════════════════
    //  NAVIGATION — page_quais nav bar  (_q suffix)
    // ══════════════════════════════════════════════════════════════════
    connect(ui->pushButton_nav_parkings_q, &QPushButton::clicked,
            this, &employees::showQuaisPage);
    connect(ui->pushButton_nav_employes_q, &QPushButton::clicked,
            this, &employees::showMainPage);
    connect(ui->pushButton_nav_bateaux_q,  &QPushButton::clicked,
            this, &employees::showBateauxPage);
    connect(ui->pushButton_nav_pecheurs_q, &QPushButton::clicked,
            this, &employees::showPecheursPage);
    connect(ui->pushButton_nav_captures_q, &QPushButton::clicked,
            this, &employees::showProduitsPage);
    connect(ui->pushButton_nav_factures_q, &QPushButton::clicked,  // ← NEW
            this, &employees::showFinancesPage);

    // ══════════════════════════════════════════════════════════════════
    //  NAVIGATION — page_produits nav bar  (_pr suffix)
    // ══════════════════════════════════════════════════════════════════
    connect(ui->pushButton_nav_captures_pr,  &QPushButton::clicked,
            this, &employees::showProduitsPage);
    connect(ui->pushButton_nav_employes_pr,  &QPushButton::clicked,
            this, &employees::showMainPage);
    connect(ui->pushButton_nav_bateaux_pr,   &QPushButton::clicked,
            this, &employees::showBateauxPage);
    connect(ui->pushButton_nav_pecheurs_pr,  &QPushButton::clicked,
            this, &employees::showPecheursPage);
    connect(ui->pushButton_nav_parkings_pr,  &QPushButton::clicked,
            this, &employees::showQuaisPage);
    connect(ui->pushButton_nav_factures_pr,  &QPushButton::clicked,  // ← NEW
            this, &employees::showFinancesPage);

    // ══════════════════════════════════════════════════════════════════
    //  NAVIGATION — page_finances nav bar  (_f suffix)  ← NEW BLOCK
    // ══════════════════════════════════════════════════════════════════
    connect(ui->pushButton_nav_factures_f,  &QPushButton::clicked,
            this, &employees::showFinancesPage);
    connect(ui->pushButton_nav_employes_f,  &QPushButton::clicked,
            this, &employees::showMainPage);
    connect(ui->pushButton_nav_bateaux_f,   &QPushButton::clicked,
            this, &employees::showBateauxPage);
    connect(ui->pushButton_nav_pecheurs_f,  &QPushButton::clicked,
            this, &employees::showPecheursPage);
    connect(ui->pushButton_nav_parkings_f,  &QPushButton::clicked,
            this, &employees::showQuaisPage);
    connect(ui->pushButton_nav_captures_f,  &QPushButton::clicked,
            this, &employees::showProduitsPage);
}

// ═══════════════════════════════════════════════════════════════════════
//  PAGE NAVIGATION
// ═══════════════════════════════════════════════════════════════════════
void employees::showLogin()
{
    ui->stackedWidget->setCurrentWidget(ui->page_login);
    ui->lineEdit_cin_login->clear();
    ui->lineEdit_password_login->clear();
    ui->lineEdit_cin_login->setFocus();
    generateCaptcha();
    ui->lineEdit_captcha_input->clear();
}

void employees::showCreateAccount()
{
    ui->stackedWidget->setCurrentWidget(ui->page_create_account);
    clearCreateAccountForm();
    ui->lineEdit_cin_create->setFocus();
}

void employees::showPasswordRecovery()
{
    ui->stackedWidget->setCurrentWidget(ui->page_password_recovery);
    ui->lineEdit_cin_recovery->clear();
    ui->lineEdit_reponse1->clear();
    ui->lineEdit_reponse2->clear();
    ui->lineEdit_reponse3->clear();
    ui->lineEdit_cin_recovery->setFocus();
}

void employees::showMainPage()
{
    ui->stackedWidget->setCurrentWidget(ui->page_main);
    updateDateInfo();

    const QList<QPushButton*> navBtns = {
        ui->pushButton_nav_bateaux, ui->pushButton_nav_pecheurs,
        ui->pushButton_nav_factures, ui->pushButton_nav_captures,
        ui->pushButton_nav_employes, ui->pushButton_nav_parkings
    };
    for (auto *btn : navBtns)
        btn->setChecked(btn == ui->pushButton_nav_employes);
}

void employees::showBateauxPage()
{
    ui->stackedWidget->setCurrentWidget(ui->page_bateaux);

    if (bateauxController)
        bateauxController->verifierChecklistIncomplete();

    const QList<QPushButton*> navBtns = {
        ui->pushButton_nav_bateaux_b, ui->pushButton_nav_pecheurs_b,
        ui->pushButton_nav_factures_b, ui->pushButton_nav_captures_b,
        ui->pushButton_nav_employes_b, ui->pushButton_nav_parkings_b
    };
    for (auto *btn : navBtns)
        btn->setChecked(btn == ui->pushButton_nav_bateaux_b);
}

void employees::showPecheursPage()
{
    ui->stackedWidget->setCurrentWidget(ui->page_pecheurs);

    if (pecheursController)
        pecheursController->loadData();

    const QList<QPushButton*> navBtns = {
        ui->pushButton_nav_bateaux_p, ui->pushButton_nav_pecheurs_p,
        ui->pushButton_nav_factures_p, ui->pushButton_nav_captures_p,
        ui->pushButton_nav_employes_p, ui->pushButton_nav_parkings_p
    };
    for (auto *btn : navBtns)
        btn->setChecked(btn == ui->pushButton_nav_pecheurs_p);
}

void employees::showQuaisPage()
{
    ui->stackedWidget->setCurrentWidget(ui->page_quais);

    if (quaisController)
        quaisController->loadData();

    const QList<QPushButton*> navBtns = {
        ui->pushButton_nav_bateaux_q, ui->pushButton_nav_pecheurs_q,
        ui->pushButton_nav_factures_q, ui->pushButton_nav_captures_q,
        ui->pushButton_nav_employes_q, ui->pushButton_nav_parkings_q
    };
    for (auto *btn : navBtns)
        btn->setChecked(btn == ui->pushButton_nav_parkings_q);
}

void employees::showProduitsPage()
{
    ui->stackedWidget->setCurrentWidget(ui->page_produits);

    if (produitsController)
        produitsController->loadData();

    const QList<QPushButton*> navBtns = {
        ui->pushButton_nav_bateaux_pr,  ui->pushButton_nav_pecheurs_pr,
        ui->pushButton_nav_factures_pr, ui->pushButton_nav_captures_pr,
        ui->pushButton_nav_employes_pr, ui->pushButton_nav_parkings_pr
    };
    for (auto *btn : navBtns)
        btn->setChecked(btn == ui->pushButton_nav_captures_pr);
}

// ─────────────────────────────────────────────────────────────── ← NEW
void employees::showFinancesPage()
{
    ui->stackedWidget->setCurrentWidget(ui->page_finances);

    // The finances controller manages its own data refresh internally.
    // Reload transactions every time the user navigates to this page
    // so edits made on other pages (e.g. salary changes) are reflected.
    if (financesController)
        financesController->loadTransactions();

    // Highlight the "Factures" button in the finances nav bar
    const QList<QPushButton*> navBtns = {
        ui->pushButton_nav_bateaux_f,  ui->pushButton_nav_pecheurs_f,
        ui->pushButton_nav_factures_f, ui->pushButton_nav_captures_f,
        ui->pushButton_nav_employes_f, ui->pushButton_nav_parkings_f
    };
    for (auto *btn : navBtns)
        btn->setChecked(btn == ui->pushButton_nav_factures_f);
}

// ═══════════════════════════════════════════════════════════════════════
//  AUTHENTICATION — CIN + PASSWORD
// ═══════════════════════════════════════════════════════════════════════
void employees::onConnexionClicked()
{
    // ── 1. CAPTCHA verification ────────────────────────────────────
    if (ui->lineEdit_captcha_input->text().trimmed().isEmpty() || !verifyCaptcha()) {
        QMessageBox::warning(this, "Vérification CAPTCHA",
                             "Veuillez vérifier que vous n'êtes pas un robot.\n\n"
                             "Entrez correctement le code de vérification affiché.");
        generateCaptcha();
        ui->lineEdit_captcha_input->clear();
        return;
    }

    QString cin = ui->lineEdit_cin_login->text().trimmed();
    QString pwd = ui->lineEdit_password_login->text().trimmed();

    if (cin.isEmpty() || pwd.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs");
        return;
    }

    QSqlQuery q;
    q.prepare("SELECT POSTE, MODULE FROM EMPLOYEES WHERE CIN = :cin AND PASSWORD = :pwd");
    q.bindValue(":cin", cin);
    q.bindValue(":pwd", pwd);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur BDD",
                              "Erreur lors de l'authentification:\n"
                                  + q.lastError().text());
        return;
    }

    if (q.next()) {
        QString role   = q.value("POSTE").toString();
        QString module = q.value("MODULE").toString().toLower().trimmed();
        currentRole = module;
        ui->label_user_info->setText("👤 " + role);
        ui->label_user_info_pr->setText("👤 " + role);
        lockNavigationToModule(module);
        QMessageBox::information(this, "Connexion réussie", "Bienvenue, " + role + " !");
    } else {
        QMessageBox::warning(this, "Erreur", "CIN ou mot de passe incorrect");
        ui->lineEdit_password_login->clear();
        ui->lineEdit_password_login->setFocus();
    }
}

// ═══════════════════════════════════════════════════════════════════════
//  AUTHENTICATION — FINGERPRINT (stub)
// ═══════════════════════════════════════════════════════════════════════
QByteArray employees::scannerEmpreinte()
{
    QMessageBox::information(this, "Empreinte digitale",
                             "Placez votre doigt sur le lecteur, puis cliquez OK.");
    return QByteArray("fingerprint_template");
}

bool employees::verifierEmpreinte(const QByteArray &templateData,
                                  QString &cin, QString &role)
{
    if (templateData.isEmpty()) return false;

    QSqlQuery q;
    q.prepare("SELECT CIN, TEMPLATE FROM EMPREINTES");
    if (!q.exec()) return false;

    while (q.next()) {
        QString    storedCin      = q.value("CIN").toString();
        QByteArray storedTemplate = q.value("TEMPLATE").toByteArray();
        if (templateData == storedTemplate) {
            QSqlQuery uq;
            uq.prepare("SELECT Role FROM Users WHERE Cin = :cin");
            uq.bindValue(":cin", storedCin);
            if (uq.exec() && uq.next()) {
                cin  = storedCin;
                role = uq.value("Role").toString();
                return true;
            }
        }
    }
    return false;
}

void employees::onEmpreinteClicked()
{
    QByteArray tpl = scannerEmpreinte();
    if (tpl.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Impossible de capturer l'empreinte.");
        return;
    }
    QString cin, role;
    if (verifierEmpreinte(tpl, cin, role)) {
        ui->label_user_info->setText("👤 " + role);
        ui->label_user_info_pr->setText("👤 " + role);
        showMainPage();
        QMessageBox::information(this, "Succès", "Bienvenue " + role + " !");
    } else {
        QMessageBox::warning(this, "Erreur", "Empreinte non reconnue.");
        ui->lineEdit_cin_login->setFocus();
    }
}

// ═══════════════════════════════════════════════════════════════════════
//  PASSWORD RECOVERY
// ═══════════════════════════════════════════════════════════════════════
void employees::onMotDePasseOublieClicked() { showPasswordRecovery(); }
void employees::onRetourLoginClicked()      { showLogin(); }

void employees::onVerifierReponsesClicked()
{
    QString cin = ui->lineEdit_cin_recovery->text().trimmed();

    if (cin.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer votre CIN");
        return;
    }

    QString r1 = ui->lineEdit_reponse1->text().trimmed();
    QString r2 = ui->lineEdit_reponse2->text().trimmed();
    QString r3 = ui->lineEdit_reponse3->text().trimmed();

    QSqlQuery q;
    q.prepare("SELECT PASSWORD FROM EMPLOYEES "
              "WHERE CIN=:cin AND REP1=:r1 AND REP2=:r2 AND REP3=:r3");
    q.bindValue(":cin", cin);
    q.bindValue(":r1",  r1);
    q.bindValue(":r2",  r2);
    q.bindValue(":r3",  r3);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur BDD", q.lastError().text());
        return;
    }

    if (q.next()) {
        QMessageBox::information(this, "Mot de passe retrouvé",
                                 "Votre mot de passe est : " + q.value(0).toString());
        showLogin();
    } else {
        QMessageBox::warning(this, "Erreur", "CIN ou réponses incorrects");
    }
}

void employees::onDeconnexionClicked()
{
    showLogin();
}

// ═══════════════════════════════════════════════════════════════════════
//  EMPLOYEE CRUD
// ═══════════════════════════════════════════════════════════════════════
void employees::onAjouterClicked()
{
    QString nom       = ui->lineEdit_nom_complet_ajout->text().trimmed();
    QDate   dateNaiss = ui->dateEdit_date_naissance_ajout->date();
    QString cin       = ui->lineEdit_cin_ajout->text().trimmed();
    QString poste     = ui->comboBox_poste_ajout->currentText();
    QString statut    = ui->comboBox_statut_ajout->currentText();
    QString telephone = ui->lineEdit_telephone_ajout->text().trimmed();
    QString adresse   = ui->lineEdit_adresse_ajout->text().trimmed();
    double  salaire   = ui->doubleSpinBox_salaire_ajout->value();

    if (nom.isEmpty() || cin.isEmpty() || telephone.isEmpty() || salaire == 0) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez remplir tous les champs obligatoires (*)");
        return;
    }

    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM Employees WHERE Cin=:cin");
    chk.bindValue(":cin", cin);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Erreur", "Un employé avec ce CIN existe déjà");
        return;
    }

    QSqlQuery seqQ;
    seqQ.exec("SELECT SEQ_EMPLOYEES.NEXTVAL FROM DUAL");
    if (!seqQ.next()) {
        QMessageBox::critical(this, "Erreur", "Impossible de générer un ID");
        return;
    }
    int newId = seqQ.value(0).toInt();

    QSqlQuery ins;
    ins.prepare("INSERT INTO Employees "
                "(ID_Emp, Nom_Comp, Date_Naissance, Cin, Poste, Statut, "
                " Num_tp, Adresse, Salaire) "
                "VALUES (:id,:nom,:date,:cin,:poste,:statut,:numtp,:adresse,:salaire)");
    ins.bindValue(":id",      newId);
    ins.bindValue(":nom",     nom);
    ins.bindValue(":date",    dateNaiss);
    ins.bindValue(":cin",     cin);
    ins.bindValue(":poste",   poste);
    ins.bindValue(":statut",  statut);
    ins.bindValue(":numtp",   telephone);
    ins.bindValue(":adresse", adresse);
    ins.bindValue(":salaire", salaire);

    if (!ins.exec()) {
        QMessageBox::critical(this, "Erreur BDD",
                              "Impossible d'ajouter l'employé:\n" + ins.lastError().text());
        return;
    }

    Employe e;
    e.id = newId; e.nom = nom;
    e.dateNaissance = dateNaiss.toString("dd/MM/yyyy");
    e.cin = cin; e.poste = poste; e.statut = statut;
    e.telephone = telephone; e.adresse = adresse;
    e.salaire = salaire; e.idTrans = 0;
    employesList.append(e);

    loadEmployeesToTable();
    QMessageBox::information(this, "Succès",
                             QString("Employé %1 ajouté avec succès!").arg(nom));
    switchToAddMode();
}

void employees::onModifierClicked()
{
    if (currentEmployeeId == -1) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un employé");
        return;
    }

    QString nom       = ui->lineEdit_nom_complet_ajout->text().trimmed();
    QDate   dateNaiss = ui->dateEdit_date_naissance_ajout->date();
    QString cin       = ui->lineEdit_cin_ajout->text().trimmed();
    QString poste     = ui->comboBox_poste_ajout->currentText();
    QString statut    = ui->comboBox_statut_ajout->currentText();
    QString telephone = ui->lineEdit_telephone_ajout->text().trimmed();
    QString adresse   = ui->lineEdit_adresse_ajout->text().trimmed();
    double  salaire   = ui->doubleSpinBox_salaire_ajout->value();

    if (nom.isEmpty() || cin.isEmpty() || telephone.isEmpty()) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez remplir tous les champs obligatoires (*)");
        return;
    }

    QSqlQuery upd;
    upd.prepare("UPDATE Employees SET Nom_Comp=:nom, Date_Naissance=:date, "
                "Cin=:cin, Poste=:poste, Statut=:statut, Num_tp=:numtp, "
                "Adresse=:adresse, Salaire=:salaire WHERE ID_Emp=:id");
    upd.bindValue(":nom",     nom);
    upd.bindValue(":date",    dateNaiss);
    upd.bindValue(":cin",     cin);
    upd.bindValue(":poste",   poste);
    upd.bindValue(":statut",  statut);
    upd.bindValue(":numtp",   telephone);
    upd.bindValue(":adresse", adresse);
    upd.bindValue(":salaire", salaire);
    upd.bindValue(":id",      currentEmployeeId);

    if (!upd.exec()) {
        QMessageBox::critical(this, "Erreur BDD",
                              "Impossible de modifier l'employé:\n" + upd.lastError().text());
        return;
    }

    for (Employe &e : employesList) {
        if (e.id != currentEmployeeId) continue;
        e.nom = nom; e.dateNaissance = dateNaiss.toString("dd/MM/yyyy");
        e.cin = cin; e.poste = poste; e.statut = statut;
        e.telephone = telephone; e.adresse = adresse; e.salaire = salaire;
        break;
    }

    loadEmployeesToTable();
    QMessageBox::information(this, "Succès", "Employé modifié avec succès!");
    switchToAddMode();
}

void employees::onSupprimerClicked()
{
    if (currentEmployeeId == -1) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un employé");
        return;
    }

    if (QMessageBox::question(this, "Confirmation", "Supprimer cet employé ?",
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    QSqlQuery del;
    del.prepare("DELETE FROM Employees WHERE ID_Emp=:id");
    del.bindValue(":id", currentEmployeeId);
    if (!del.exec()) {
        QMessageBox::critical(this, "Erreur BDD",
                              "Impossible de supprimer l'employé:\n" + del.lastError().text());
        return;
    }

    for (int i = 0; i < employesList.size(); ++i)
        if (employesList[i].id == currentEmployeeId) { employesList.removeAt(i); break; }

    loadEmployeesToTable();
    QMessageBox::information(this, "Succès", "Employé supprimé avec succès!");
    switchToAddMode();
}

void employees::onEmployeSelected()
{
    if (ui->tableWidget_employes->selectedItems().isEmpty()) {
        switchToAddMode(); return;
    }

    int row   = ui->tableWidget_employes->currentRow();
    int empId = ui->tableWidget_employes->item(row, 0)->text().toInt();
    currentEmployeeId = empId;

    for (const Employe &emp : employesList) {
        if (emp.id != empId) continue;

        ui->lineEdit_nom_complet_ajout->setText(emp.nom);
        QStringList p = emp.dateNaissance.split('/');
        if (p.size() == 3)
            ui->dateEdit_date_naissance_ajout->setDate(
                QDate(p[2].toInt(), p[1].toInt(), p[0].toInt()));
        ui->lineEdit_cin_ajout->setText(emp.cin);
        ui->comboBox_poste_ajout->setCurrentText(emp.poste);
        ui->comboBox_statut_ajout->setCurrentText(emp.statut);
        ui->lineEdit_telephone_ajout->setText(emp.telephone);
        ui->lineEdit_adresse_ajout->setText(emp.adresse);
        ui->doubleSpinBox_salaire_ajout->setValue(emp.salaire);
        switchToEditMode();
        break;
    }
}

// ═══════════════════════════════════════════════════════════════════════
//  SEARCH & SORT
// ═══════════════════════════════════════════════════════════════════════
void employees::onRechercheChanged(const QString &text)
{
    QString t = text.toLower();
    for (int row = 0; row < ui->tableWidget_employes->rowCount(); ++row) {
        bool show = false;
        for (int col = 0; col < ui->tableWidget_employes->columnCount(); ++col) {
            QTableWidgetItem *it = ui->tableWidget_employes->item(row, col);
            if (it && it->text().toLower().contains(t)) { show = true; break; }
        }
        ui->tableWidget_employes->setRowHidden(row, !show);
    }
}

void employees::onTriChanged(int index)
{
    switch (index) {
    case 0: std::sort(employesList.begin(), employesList.end(),
                  [](const Employe &a, const Employe &b){ return a.nom < b.nom; });
        break;
    case 1: std::sort(employesList.begin(), employesList.end(),
                  [](const Employe &a, const Employe &b){ return a.nom > b.nom; });
        break;
    case 2: std::sort(employesList.begin(), employesList.end(),
                  [](const Employe &a, const Employe &b){
                      auto p = [](const QString &s){
                          QStringList v = s.split('/');
                          return v.size()==3
                                     ? QDate(v[2].toInt(),v[1].toInt(),v[0].toInt())
                                     : QDate();
                      };
                      return p(a.dateNaissance) < p(b.dateNaissance);
                  });
        break;
    case 3: std::sort(employesList.begin(), employesList.end(),
                  [](const Employe &a, const Employe &b){ return a.salaire > b.salaire; });
        break;
    case 4: std::sort(employesList.begin(), employesList.end(),
                  [](const Employe &a, const Employe &b){ return a.statut < b.statut; });
        break;
    }
    loadEmployeesToTable();
}

void employees::onResetFiltres()
{
    ui->lineEdit_recherche->clear();
    ui->comboBox_tri->setCurrentIndex(0);
    loadEmployeesToTable();
}

// ═══════════════════════════════════════════════════════════════════════
//  MODE SWITCHING
// ═══════════════════════════════════════════════════════════════════════
void employees::switchToAddMode()
{
    currentEmployeeId = -1;
    clearAddForm();

    ui->groupBox_ajout->setTitle("➕ Ajouter un Nouvel Employé");
    ui->groupBox_ajout->setStyleSheet(
        "QGroupBox { border-left: 3px solid #27a860; }");

    ui->pushButton_ajouter->setVisible(true);
    ui->pushButton_modifier->setVisible(false);
    ui->pushButton_modifier->setEnabled(false);
    ui->pushButton_supprimer->setVisible(false);
    ui->pushButton_supprimer->setEnabled(false);
    ui->pushButton_annuler->setVisible(false);
}

void employees::switchToEditMode()
{
    ui->groupBox_ajout->setTitle("✏️ Modifier l'Employé");
    ui->groupBox_ajout->setStyleSheet(
        "QGroupBox { border-left: 3px solid #9b7535; }");

    ui->pushButton_ajouter->setVisible(false);
    ui->pushButton_modifier->setVisible(true);
    ui->pushButton_modifier->setEnabled(true);
    ui->pushButton_supprimer->setVisible(true);
    ui->pushButton_supprimer->setEnabled(true);
    ui->pushButton_annuler->setVisible(true);
}

// ═══════════════════════════════════════════════════════════════════════
//  DATABASE LOADING
// ═══════════════════════════════════════════════════════════════════════
void employees::loadEmployeesFromDB()
{
    employesList.clear();
    nextEmployeeId = 1;

    QSqlQuery q;
    q.prepare("SELECT ID_Emp, Nom_Comp, Date_Naissance, Cin, Poste, Statut, "
              "Num_tp, Adresse, Salaire FROM Employees ORDER BY ID_Emp");

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur BDD",
                              "Impossible de charger les employés:\n"
                                  + q.lastError().text());
        return;
    }

    while (q.next()) {
        Employe emp;
        emp.id            = q.value("ID_Emp").toInt();
        emp.nom           = q.value("Nom_Comp").toString();
        emp.dateNaissance = q.value("Date_Naissance").toDate().toString("dd/MM/yyyy");
        emp.cin           = q.value("Cin").toString();
        emp.poste         = q.value("Poste").toString();
        emp.statut        = q.value("Statut").toString();
        emp.telephone     = q.value("Num_tp").toString();
        emp.adresse       = q.value("Adresse").toString();
        emp.salaire       = q.value("Salaire").toDouble();
        emp.idTrans       = 0;
        employesList.append(emp);
        if (emp.id >= nextEmployeeId) nextEmployeeId = emp.id + 1;
    }

    loadEmployeesToTable();
}

void employees::loadEmployeesToTable()
{
    ui->tableWidget_employes->setRowCount(0);

    for (const Employe &emp : employesList) {
        int row = ui->tableWidget_employes->rowCount();
        ui->tableWidget_employes->insertRow(row);
        ui->tableWidget_employes->setItem(
            row, 0, new QTableWidgetItem(QString::number(emp.id)));
        ui->tableWidget_employes->setItem(
            row, 1, new QTableWidgetItem(emp.nom));
        ui->tableWidget_employes->setItem(
            row, 2, new QTableWidgetItem(emp.dateNaissance));
        ui->tableWidget_employes->setItem(
            row, 3, new QTableWidgetItem(emp.cin));
        ui->tableWidget_employes->setItem(
            row, 4, new QTableWidgetItem(emp.poste));
        ui->tableWidget_employes->setItem(
            row, 5, new QTableWidgetItem(emp.statut));
        ui->tableWidget_employes->setItem(
            row, 6, new QTableWidgetItem(emp.telephone));
        ui->tableWidget_employes->setItem(
            row, 7, new QTableWidgetItem(emp.adresse));
        ui->tableWidget_employes->setItem(
            row, 8, new QTableWidgetItem(
                QString::number(emp.salaire, 'f', 2) + " DT"));
    }
    updateStatistics();
}

// ═══════════════════════════════════════════════════════════════════════
//  UTILITIES
// ═══════════════════════════════════════════════════════════════════════
void employees::updateStatistics()
{
    int total=0, actifs=0, enConge=0, suspendus=0;
    for (const Employe &e : employesList) {
        ++total;
        if      (e.statut == "Actif")                              ++actifs;
        else if (e.statut == "En_conge" || e.statut == "En_congé") ++enConge;
        else if (e.statut == "Suspendu")                           ++suspendus;
    }
    ui->label_total_count->setText(QString::number(total));
    ui->label_actifs_count->setText(QString::number(actifs));
    ui->label_conge_count->setText(QString::number(enConge));
    ui->label_suspendus_count->setText(QString::number(suspendus));
}

void employees::updateDateInfo()
{
    QDateTime now = QDateTime::currentDateTime();
    const QStringList jours = {"Lundi","Mardi","Mercredi","Jeudi",
                               "Vendredi","Samedi","Dimanche"};
    const QStringList mois  = {"Janvier","Février","Mars","Avril","Mai","Juin",
                              "Juillet","Août","Septembre","Octobre","Novembre","Décembre"};
    ui->label_date_info->setText(
        QString("📅 %1 %2 %3 %4")
            .arg(jours[now.date().dayOfWeek() - 1])
            .arg(now.date().day(), 2, 10, QChar('0'))
            .arg(mois[now.date().month() - 1])
            .arg(now.date().year()));
}

void employees::clearAddForm()
{
    ui->lineEdit_nom_complet_ajout->clear();
    ui->lineEdit_cin_ajout->clear();
    ui->lineEdit_telephone_ajout->clear();
    ui->lineEdit_adresse_ajout->clear();
    ui->doubleSpinBox_salaire_ajout->setValue(0.0);
    ui->dateEdit_date_naissance_ajout->setDate(QDate::currentDate().addYears(-25));
}

void employees::onExporterClicked()
{
    QMessageBox::information(this, "Export PDF",
                             "Fonctionnalité d'export PDF à implémenter");
}

void employees::onStatistiquesClicked()
{
    int    total=0, actifs=0, enConge=0, suspendus=0;
    double salaireTotal = 0;
    for (const Employe &e : employesList) {
        ++total;
        if      (e.statut=="Actif")                              ++actifs;
        else if (e.statut=="En_conge"||e.statut=="En_congé")    ++enConge;
        else if (e.statut=="Suspendu")                           ++suspendus;
        salaireTotal += e.salaire;
    }
    double moy = total > 0 ? salaireTotal / total : 0;

    QMessageBox::information(this, "Statistiques",
                             QString("📊 STATISTIQUES DÉTAILLÉES\n\n"
                                     "Total : %1\n✅ Actifs : %2\n🏖️ En congé : %3\n⏸️ Suspendus : %4\n\n"
                                     "💰 Salaire total : %5 DT\n💵 Salaire moyen : %6 DT")
                                 .arg(total).arg(actifs).arg(enConge).arg(suspendus)
                                 .arg(salaireTotal,0,'f',2).arg(moy,0,'f',2));
}

// ═══════════════════════════════════════════════════════════════════════
//  CAPTCHA
// ═══════════════════════════════════════════════════════════════════════
void employees::generateCaptcha()
{
    const QString chars = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    captchaCode = "";
    for (int i = 0; i < 6; i++)
        captchaCode += chars[QRandomGenerator::global()->bounded(chars.size())];

    QPixmap pixmap(200, 60);
    pixmap.fill(QColor("#1a2a3a"));

    QPainter painter(&pixmap);

    // Noise lines
    painter.setPen(QPen(QColor(80, 120, 160), 1));
    for (int i = 0; i < 8; i++) {
        painter.drawLine(
            QRandomGenerator::global()->bounded(200),
            QRandomGenerator::global()->bounded(60),
            QRandomGenerator::global()->bounded(200),
            QRandomGenerator::global()->bounded(60));
    }

    // Characters with random rotation and color
    for (int i = 0; i < captchaCode.size(); i++) {
        painter.save();
        int x = 10 + i * 30;
        int y = 38 + QRandomGenerator::global()->bounded(12) - 6;
        painter.translate(x, y);
        painter.rotate(QRandomGenerator::global()->bounded(30) - 15);

        int r = 150 + QRandomGenerator::global()->bounded(105);
        int g = 150 + QRandomGenerator::global()->bounded(105);
        int b = 200 + QRandomGenerator::global()->bounded(55);
        painter.setPen(QColor(r, g, b));
        painter.setFont(QFont("Arial", 20, QFont::Bold));
        painter.drawText(0, 0, QString(captchaCode[i]));
        painter.restore();
    }

    painter.end();
    ui->label_captcha_image->setPixmap(pixmap);
}

bool employees::verifyCaptcha()
{
    return ui->lineEdit_captcha_input->text().trimmed().toUpper() == captchaCode;
}

void employees::onRefreshCaptchaClicked()
{
    generateCaptcha();
    ui->lineEdit_captcha_input->clear();
}

// ═══════════════════════════════════════════════════════════════════════
//  ACCOUNT CREATION
// ═══════════════════════════════════════════════════════════════════════
void employees::onCreerComptePageClicked()
{
    showCreateAccount();
}

void employees::onRetourLoginFromCreateClicked()
{
    showLogin();
}

void employees::clearCreateAccountForm()
{
    ui->lineEdit_cin_create->clear();
    ui->lineEdit_password_create->clear();
    ui->lineEdit_confirm_password_create->clear();
    ui->comboBox_role_create->setCurrentIndex(0);
    ui->lineEdit_reponse1_create->clear();
    ui->lineEdit_reponse2_create->clear();
    ui->lineEdit_reponse3_create->clear();
}

void employees::onSaveNewAccountClicked()
{
    QString cin      = ui->lineEdit_cin_create->text().trimmed();
    QString password = ui->lineEdit_password_create->text().trimmed();
    QString confirm  = ui->lineEdit_confirm_password_create->text().trimmed();
    QString role     = ui->comboBox_role_create->currentText();
    QString rep1     = ui->lineEdit_reponse1_create->text().trimmed();
    QString rep2     = ui->lineEdit_reponse2_create->text().trimmed();
    QString rep3     = ui->lineEdit_reponse3_create->text().trimmed();

    // ── Field validation ──────────────────────────────────────────────
    if (cin.isEmpty() || password.isEmpty() || confirm.isEmpty()
        || rep1.isEmpty() || rep2.isEmpty() || rep3.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs obligatoires (*)");
        return;
    }

    if (cin.length() < 8) {
        QMessageBox::warning(this, "Erreur", "Le numéro CIN doit contenir au moins 8 chiffres");
        ui->lineEdit_cin_create->setFocus();
        return;
    }

    if (password.length() < 6) {
        QMessageBox::warning(this, "Erreur", "Le mot de passe doit contenir au moins 6 caractères");
        ui->lineEdit_password_create->setFocus();
        return;
    }

    if (password != confirm) {
        QMessageBox::warning(this, "Erreur", "Les mots de passe ne correspondent pas");
        ui->lineEdit_confirm_password_create->clear();
        ui->lineEdit_confirm_password_create->setFocus();
        return;
    }

    // ── Check for duplicate CIN ───────────────────────────────────────
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM Users WHERE Cin = :cin");
    checkQuery.bindValue(":cin", cin);
    if (checkQuery.exec() && checkQuery.next() && checkQuery.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Erreur",
                             "Un compte avec ce CIN existe déjà.\nVeuillez utiliser un autre CIN.");
        ui->lineEdit_cin_create->setFocus();
        return;
    }

    // ── Insert into DB ────────────────────────────────────────────────
    QSqlQuery query;
    query.prepare(
        "INSERT INTO Users (Cin, Password, Role, Question1, Question2, Question3) "
        "VALUES (:cin, :pwd, :role, :q1, :q2, :q3)");
    query.bindValue(":cin",  cin);
    query.bindValue(":pwd",  password);
    query.bindValue(":role", role);
    query.bindValue(":q1",   rep1);
    query.bindValue(":q2",   rep2);
    query.bindValue(":q3",   rep3);

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur BDD",
                              "Impossible de créer le compte:\n" + query.lastError().text());
        return;
    }

    QMessageBox::information(this, "Compte Créé",
                             QString("✅ Compte créé avec succès!\n\n"
                                     "CIN   : %1\n"
                                     "Rôle  : %2\n\n"
                                     "Vous pouvez maintenant vous connecter.").arg(cin).arg(role));
    showLogin();
}

// ═══════════════════════════════════════════════════════════════════════
//  MODULE ACCESS CONTROL
//  Navigate to the employee's assigned module and hide nav buttons
//  that lead to other modules so they can't leave their page.
// ═══════════════════════════════════════════════════════════════════════
void employees::lockNavigationToModule(const QString &module)
{
    // module → show function
    if      (module == "bateaux")  showBateauxPage();
    else if (module == "pecheurs") showPecheursPage();
    else if (module == "quais")    showQuaisPage();
    else if (module == "produits") showProduitsPage();
    else if (module == "finances") showFinancesPage();
    else { showMainPage(); return; }  // admin gets full access

    // Nav button names use these module keys (UI naming convention):
    //   bateaux → "bateaux",  pecheurs → "pecheurs",  quais → "parkings"
    //   produits → "captures",  finances → "factures"
    // Page suffixes: (no suffix)=main, _b=bateaux, _p=pecheurs,
    //                _q=quais, _pr=produits, _f=finances
    static const QStringList pageSuffixes   = {"", "_b", "_p", "_q", "_pr", "_f"};
    static const QStringList allNavKeys     = {"bateaux","pecheurs","parkings","captures","factures","employes"};

    // Which nav key is "home" for this module?
    QString ownKey;
    if      (module == "bateaux")  ownKey = "bateaux";
    else if (module == "pecheurs") ownKey = "pecheurs";
    else if (module == "quais")    ownKey = "parkings";
    else if (module == "produits") ownKey = "captures";
    else if (module == "finances") ownKey = "factures";

    for (const QString &suffix : pageSuffixes) {
        for (const QString &key : allNavKeys) {
            QPushButton *btn = findChild<QPushButton*>("pushButton_nav_" + key + suffix);
            if (!btn) continue;
            // Keep only the button that navigates to THIS module; hide the rest
            btn->setVisible(key == ownKey);
        }
    }
}
