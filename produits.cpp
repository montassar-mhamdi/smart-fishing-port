#include "produits.h"
#include "ui_employees.h"   // ← merged UI (all produits widgets have _pr suffix)
#include "rapport.h"
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QMessageBox>
#include <QDate>
#include <QDateTime>
#include <QHeaderView>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QFileDialog>
#include <QPrinter>
#include <QTextDocument>
#include <QRegularExpressionValidator>
#include <QDialog>
#include <QTableWidget>
#include <QProgressBar>
#include <QScrollArea>
#include <QFont>
#include <QFrame>
#include <QGridLayout>
#include <QApplication>
#include <QScreen>
#include <QStyle>
#include <QPainter>
#include <limits>
#include <algorithm>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextEdit>
#include <QSslConfiguration>
#include <QUrl>
#include <QShortcut>
#include <QMenu>
#include <QAction>
#include <QComboBox>

// ============================================================================
// CONFIGURATION API GROQ (prediction feature)
// ============================================================================

static const QString PRODUITS_API_KEY   = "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";
static const QString PRODUITS_API_URL   = "https://api.groq.com/openai/v1/chat/completions";
static const QString PRODUITS_API_MODEL = "llama-3.3-70b-versatile";

// ============================================================================
// CONSTRUCTOR / DESTRUCTOR
// ============================================================================

produits::produits(QWidget *page, Ui::employees *mainUi, QObject *parent)
    : QObject(parent)
    , ui(mainUi)
    , m_page(page)
    , currentProduitId(-1)
    , m_isSelecting(false)
    , m_rapport(new Rapport(this))
    , m_networkManager(nullptr)
    , m_predictionDialog(nullptr)
    , m_predictionTextEdit(nullptr)
    , m_predictButton(nullptr)
    , m_productComboBox(nullptr)
    , m_statusLabel(nullptr)
{
    // Input validator on the product name field
    QRegularExpressionValidator *validatorNom = new QRegularExpressionValidator(
        QRegularExpression("^[A-Za-zÀ-ÿ\\s\\-]+$"), this);
    ui->lineEdit_nom_produit_pr->setValidator(validatorNom);

    // Table appearance
    ui->tableWidget_produits_pr->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_produits_pr->verticalHeader()->setVisible(false);
    ui->tableWidget_produits_pr->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget_produits_pr->setEditTriggers(QAbstractItemView::NoEditTriggers);

    setupConnections();
    updateDateInfo();
    switchToAddMode();

    // Initial data load
    refreshTable();
}

produits::~produits()
{
    // ui is owned by employees — do NOT delete it here
}

// Called every time the user navigates to page_produits
void produits::loadData()
{
    refreshTable();
    updateStatistics();
    updateDateInfo();
}

// ============================================================================
// CONNECTIONS
// ============================================================================

void produits::setupConnections()
{
    connect(ui->pushButton_ajouter_pr,       &QPushButton::clicked,
            this, &produits::onAjouterClicked);
    connect(ui->pushButton_modifier_pr,      &QPushButton::clicked,
            this, &produits::onModifierClicked);
    connect(ui->pushButton_supprimer_pr,     &QPushButton::clicked,
            this, &produits::onSupprimerClicked);
    connect(ui->pushButton_annuler_pr,       &QPushButton::clicked,
            this, &produits::onAnnulerClicked);
    connect(ui->tableWidget_produits_pr,     &QTableWidget::itemSelectionChanged,
            this, &produits::onProduitSelected);
    connect(ui->lineEdit_recherche_pr,       &QLineEdit::textChanged,
            this, &produits::onRechercheChanged);
    connect(ui->comboBox_tri_pr,             QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &produits::onTriChanged);
    connect(ui->pushButton_reset_filtres_pr, &QPushButton::clicked,
            this, &produits::onResetFiltres);
    connect(ui->pushButton_exporter_pr,      &QPushButton::clicked,
            this, &produits::onExporterClicked);
    connect(ui->pushButton_statistiques_pr,  &QPushButton::clicked,
            this, &produits::onStatistiquesClicked);
    connect(ui->pushButton_classement_pr,    &QPushButton::clicked,
            this, &produits::onClassementRentabiliteClicked);
    connect(ui->pushButton_archivage_pr,     &QPushButton::clicked,
            this, &produits::onArchivageAutomatiqueClicked);
    connect(ui->pushButton_voir_archive_pr,  &QPushButton::clicked,
            this, &produits::onVoirArchiveClicked);
    connect(ui->pushButton_prediction_ia_pr, &QPushButton::clicked,
            this, &produits::onPredictionAPI);

    // Prediction feature — also accessible via Ctrl+P shortcut and right-click on Statistiques button
    QShortcut *predShortcut = new QShortcut(QKeySequence("Ctrl+P"), m_page);
    connect(predShortcut, &QShortcut::activated, this, &produits::onPredictionAPI);

    // Add "Prédiction IA" to a context menu on the Statistiques button
    ui->pushButton_statistiques_pr->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->pushButton_statistiques_pr, &QPushButton::customContextMenuRequested,
            m_page, [this](const QPoint &pos) {
        QMenu menu;
        QAction *act = menu.addAction("Prédiction IA (Ctrl+P)");
        connect(act, &QAction::triggered, this, &produits::onPredictionAPI);
        menu.exec(ui->pushButton_statistiques_pr->mapToGlobal(pos));
    });
}

// ============================================================================
// MODE SWITCHING
// ============================================================================

void produits::switchToAddMode()
{
    currentProduitId = -1;
    clearAddForm();

    ui->groupBox_produit_pr->setTitle("➕ Ajouter un Nouveau Produit");
    ui->groupBox_produit_pr->setStyleSheet("QGroupBox { border-left: 3px solid #27a860; }");

    ui->pushButton_ajouter_pr->setVisible(true);
    ui->pushButton_ajouter_pr->setEnabled(true);
    ui->pushButton_modifier_pr->setVisible(false);
    ui->pushButton_modifier_pr->setEnabled(false);
    ui->pushButton_supprimer_pr->setVisible(false);
    ui->pushButton_supprimer_pr->setEnabled(false);
    ui->pushButton_annuler_pr->setVisible(false);
    ui->pushButton_annuler_pr->setEnabled(false);

    m_isSelecting = true;
    ui->tableWidget_produits_pr->clearSelection();
    m_isSelecting = false;
}

void produits::switchToEditMode()
{
    ui->groupBox_produit_pr->setTitle("✏️ Modifier le Produit");
    ui->groupBox_produit_pr->setStyleSheet("QGroupBox { border-left: 3px solid #9b7535; }");

    ui->pushButton_ajouter_pr->setVisible(false);
    ui->pushButton_ajouter_pr->setEnabled(false);
    ui->pushButton_modifier_pr->setVisible(true);
    ui->pushButton_modifier_pr->setEnabled(true);
    ui->pushButton_supprimer_pr->setVisible(true);
    ui->pushButton_supprimer_pr->setEnabled(true);
    ui->pushButton_annuler_pr->setVisible(true);
    ui->pushButton_annuler_pr->setEnabled(true);
}

void produits::clearAddForm()
{
    ui->lineEdit_nom_produit_pr->clear();
    ui->comboBox_categorie_pr->setCurrentIndex(0);
    ui->doubleSpinBox_prix_unitaire_pr->setValue(0.0);
    ui->doubleSpinBox_stock_pr->setValue(0.0);
    ui->lineEdit_origine_pr->clear();
    ui->comboBox_statut_pr->setCurrentIndex(0);
}

// ============================================================================
// VALIDATION
// ============================================================================

bool produits::validateForm()
{
    QString nom    = ui->lineEdit_nom_produit_pr->text().trimmed();
    QString origine= ui->lineEdit_origine_pr->text().trimmed();
    double  prix   = ui->doubleSpinBox_prix_unitaire_pr->value();
    double  stock  = ui->doubleSpinBox_stock_pr->value();

    if (nom.isEmpty() || nom.length() < 2 || origine.isEmpty()
        || prix <= 0.0 || stock < 0.0) {
        QStringList err;
        if (nom.isEmpty())       err << "- Le nom est obligatoire.";
        else if (nom.length()<2) err << "- Le nom doit contenir au moins 2 caractères.";
        if (origine.isEmpty())   err << "- L'origine est obligatoire.";
        if (prix <= 0.0)         err << "- Le prix doit être supérieur à 0.";
        if (stock < 0.0)         err << "- Le stock ne peut pas être négatif.";
        QMessageBox::warning(m_page, "Champs invalides",
                             "Corrigez les erreurs suivantes :\n\n" + err.join("\n"));
        return false;
    }
    return true;
}

// ============================================================================
// CRUD
// ============================================================================

void produits::onAjouterClicked()
{
    if (!validateForm()) return;

    QString nom      = ui->lineEdit_nom_produit_pr->text().trimmed();
    QString categorie= ui->comboBox_categorie_pr->currentText();
    double  prix     = ui->doubleSpinBox_prix_unitaire_pr->value();
    double  stock    = ui->doubleSpinBox_stock_pr->value();
    QString origine  = ui->lineEdit_origine_pr->text().trimmed();
    QString statut   = ui->comboBox_statut_pr->currentText();

    // Duplicate check
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM produits "
                "WHERE UPPER(nom)=UPPER(:n) AND UPPER(origine)=UPPER(:o)");
    chk.bindValue(":n", nom);
    chk.bindValue(":o", origine);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        QMessageBox::warning(m_page, "Doublon",
                             QString("Le produit '%1' de '%2' existe déjà.").arg(nom, origine));
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO produits "
              "(id, nom, categorie, prix_unitaire, stock, origine, statut, date_ajout) "
              "VALUES (seq_produits.NEXTVAL, :nom, :cat, :prix, :stock, :orig, :stat, SYSDATE)");
    q.bindValue(":nom",   nom);
    q.bindValue(":cat",   categorie);
    q.bindValue(":prix",  prix);
    q.bindValue(":stock", stock);
    q.bindValue(":orig",  origine);
    q.bindValue(":stat",  statut);

    if (q.exec()) {
        QMessageBox::information(m_page, "Succès",
                                 QString("Produit '%1' ajouté !").arg(nom));
        refreshTable();
        genererRapportAutomatique();
        switchToAddMode();
    } else {
        QMessageBox::critical(m_page, "Erreur SQL",
                              "Échec ajout :\n" + q.lastError().text());
    }
}

void produits::onModifierClicked()
{
    if (currentProduitId == -1) {
        QMessageBox::warning(m_page, "Sélection", "Veuillez sélectionner un produit.");
        return;
    }
    if (!validateForm()) return;

    QString nom      = ui->lineEdit_nom_produit_pr->text().trimmed();
    QString categorie= ui->comboBox_categorie_pr->currentText();
    double  prix     = ui->doubleSpinBox_prix_unitaire_pr->value();
    double  stock    = ui->doubleSpinBox_stock_pr->value();
    QString origine  = ui->lineEdit_origine_pr->text().trimmed();
    QString statut   = ui->comboBox_statut_pr->currentText();

    // Duplicate check (excluding this row)
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM produits "
                "WHERE UPPER(nom)=UPPER(:n) AND UPPER(origine)=UPPER(:o) AND id!=:id");
    chk.bindValue(":n",  nom);
    chk.bindValue(":o",  origine);
    chk.bindValue(":id", currentProduitId);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        QMessageBox::warning(m_page, "Doublon",
                             QString("Un autre produit '%1' de '%2' existe déjà.")
                                 .arg(nom, origine));
        return;
    }

    QSqlQuery q;
    q.prepare("UPDATE produits SET nom=:nom, categorie=:cat, prix_unitaire=:prix, "
              "stock=:stock, origine=:orig, statut=:stat WHERE id=:id");
    q.bindValue(":nom",   nom);
    q.bindValue(":cat",   categorie);
    q.bindValue(":prix",  prix);
    q.bindValue(":stock", stock);
    q.bindValue(":orig",  origine);
    q.bindValue(":stat",  statut);
    q.bindValue(":id",    currentProduitId);

    if (q.exec()) {
        QMessageBox::information(m_page, "Succès", "Produit modifié avec succès.");
        refreshTable();
        genererRapportAutomatique();
        switchToAddMode();
    } else {
        QMessageBox::critical(m_page, "Erreur SQL",
                              "Échec modification :\n" + q.lastError().text());
    }
}

void produits::onSupprimerClicked()
{
    if (currentProduitId == -1) {
        QMessageBox::warning(m_page, "Sélection",
                             "Veuillez sélectionner un produit à supprimer.");
        return;
    }

    QString nom = ui->lineEdit_nom_produit_pr->text().trimmed();
    if (QMessageBox::question(m_page, "Confirmation",
                              QString("Supprimer le produit '%1' ?\nCette action est irréversible.")
                                  .arg(nom),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    QSqlQuery q;
    q.prepare("DELETE FROM produits WHERE id = :id");
    q.bindValue(":id", currentProduitId);
    if (q.exec()) {
        QMessageBox::information(m_page, "Succès",
                                 QString("Produit '%1' supprimé.").arg(nom));
        refreshTable();
        genererRapportAutomatique();
        switchToAddMode();
    } else {
        QMessageBox::critical(m_page, "Erreur SQL",
                              "Échec suppression :\n" + q.lastError().text());
    }
}

void produits::onAnnulerClicked()
{
    switchToAddMode();
}




// ============================================================================
// ROW SELECTION
// ============================================================================

void produits::onProduitSelected()
{
    if (m_isSelecting) return;
    QList<QTableWidgetItem*> sel = ui->tableWidget_produits_pr->selectedItems();
    if (sel.isEmpty()) return;
    int row = ui->tableWidget_produits_pr->currentRow();
    if (row < 0) return;

    QTableWidgetItem *idItem = ui->tableWidget_produits_pr->item(row, 0);
    if (!idItem) return;
    currentProduitId = idItem->text().toInt();

    ui->lineEdit_nom_produit_pr->setText(
        ui->tableWidget_produits_pr->item(row, 1)->text());
    ui->comboBox_categorie_pr->setCurrentText(
        ui->tableWidget_produits_pr->item(row, 2)->text());

    QString prixText = ui->tableWidget_produits_pr->item(row, 3)->text();
    prixText.remove(" TND/kg");
    ui->doubleSpinBox_prix_unitaire_pr->setValue(prixText.trimmed().toDouble());

    QString stockText = ui->tableWidget_produits_pr->item(row, 4)->text();
    stockText.remove(" kg");
    ui->doubleSpinBox_stock_pr->setValue(stockText.trimmed().toDouble());

    ui->lineEdit_origine_pr->setText(
        ui->tableWidget_produits_pr->item(row, 5)->text());
    ui->comboBox_statut_pr->setCurrentText(
        ui->tableWidget_produits_pr->item(row, 6)->text());

    switchToEditMode();
}

// ============================================================================
// SEARCH, SORT, REFRESH
// ============================================================================

void produits::onRechercheChanged(const QString &text)
{
    QString s = text.toLower().trimmed();
    for (int row = 0; row < ui->tableWidget_produits_pr->rowCount(); ++row) {
        bool show = false;
        for (int col = 1; col < ui->tableWidget_produits_pr->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableWidget_produits_pr->item(row, col);
            if (item && item->text().toLower().contains(s)) {
                show = true;
                break;
            }
        }
        ui->tableWidget_produits_pr->setRowHidden(row, !show);
    }
}

void produits::onTriChanged(int index)
{
    QString orderBy;
    switch (index) {
    case 0: orderBy = "nom ASC";           break;
    case 1: orderBy = "nom DESC";          break;
    case 2: orderBy = "prix_unitaire ASC"; break;
    case 3: orderBy = "prix_unitaire DESC";break;
    case 4: orderBy = "stock ASC";         break;
    case 5: orderBy = "stock DESC";        break;
    default: orderBy = "id ASC";           break;
    }
    refreshTable(orderBy);
}

void produits::onResetFiltres()
{
    ui->lineEdit_recherche_pr->clear();
    ui->comboBox_tri_pr->setCurrentIndex(0);
    refreshTable();
}

void produits::refreshTable(const QString &orderBy)
{
    ui->tableWidget_produits_pr->setRowCount(0);

    QString qs = "SELECT id, nom, categorie, prix_unitaire, stock, origine, statut "
                 "FROM produits ORDER BY "
                 + (orderBy.isEmpty() ? "id ASC" : orderBy);

    QSqlQuery q;
    if (!q.exec(qs)) {
        QMessageBox::critical(m_page, "Erreur",
                              "Impossible de charger les produits :\n" + q.lastError().text());
        return;
    }

    while (q.next()) {
        int row = ui->tableWidget_produits_pr->rowCount();
        ui->tableWidget_produits_pr->insertRow(row);

        QString statut = q.value(6).toString();

        auto mkItem = [](const QString &txt,
                         Qt::AlignmentFlag align = Qt::AlignLeft) -> QTableWidgetItem * {
            QTableWidgetItem *it = new QTableWidgetItem(txt);
            it->setTextAlignment(align | Qt::AlignVCenter);
            it->setFlags(it->flags() & ~Qt::ItemIsEditable);
            return it;
        };

        ui->tableWidget_produits_pr->setItem(row, 0,
                                             mkItem(q.value(0).toString(), Qt::AlignCenter));
        ui->tableWidget_produits_pr->setItem(row, 1,
                                             mkItem(q.value(1).toString()));
        ui->tableWidget_produits_pr->setItem(row, 2,
                                             mkItem(q.value(2).toString()));
        ui->tableWidget_produits_pr->setItem(row, 3,
                                             mkItem(QString::number(q.value(3).toDouble(), 'f', 2) + " TND/kg",
                                                    Qt::AlignRight));
        ui->tableWidget_produits_pr->setItem(row, 4,
                                             mkItem(QString::number(q.value(4).toDouble(), 'f', 1) + " kg",
                                                    Qt::AlignRight));
        ui->tableWidget_produits_pr->setItem(row, 5,
                                             mkItem(q.value(5).toString()));
        ui->tableWidget_produits_pr->setItem(row, 6,
                                             mkItem(statut, Qt::AlignCenter));

        // Row background by status
        QColor bg = Qt::white;
        if (statut.contains("Disponible"))  bg = QColor(220, 255, 220);
        else if (statut.contains("Attente")) bg = QColor(255, 248, 200);
        else if (statut.contains("puis"))    bg = QColor(255, 220, 220);
        for (int c = 0; c < ui->tableWidget_produits_pr->columnCount(); ++c)
            if (ui->tableWidget_produits_pr->item(row, c))
                ui->tableWidget_produits_pr->item(row, c)->setBackground(bg);
    }

    updateStatistics();
}

void produits::updateStatistics()
{
    auto cnt = [](const QString &sql) -> int {
        QSqlQuery q;
        if (q.exec(sql) && q.next()) return q.value(0).toInt();
        return 0;
    };
    ui->label_total_count_pr->setText(
        QString::number(cnt("SELECT COUNT(*) FROM produits")));
    ui->label_disponible_count_pr->setText(
        QString::number(cnt("SELECT COUNT(*) FROM produits WHERE statut LIKE '%Disponible%'")));
    ui->label_attente_count_pr->setText(
        QString::number(cnt("SELECT COUNT(*) FROM produits WHERE statut LIKE '%Attente%'")));
    ui->label_epuise_count_pr->setText(
        QString::number(cnt("SELECT COUNT(*) FROM produits WHERE statut LIKE '%puis%'")));
}

// ============================================================================
// DATE INFO
// ============================================================================

void produits::updateDateInfo()
{
    QDateTime now = QDateTime::currentDateTime();
    const QStringList jours = {"Lundi","Mardi","Mercredi","Jeudi",
                               "Vendredi","Samedi","Dimanche"};
    const QStringList mois  = {"Janvier","Février","Mars","Avril","Mai","Juin",
                              "Juillet","Août","Septembre","Octobre","Novembre","Décembre"};
    ui->label_date_info_pr->setText(
        QString("📅 %1 %2 %3 %4")
            .arg(jours[now.date().dayOfWeek() - 1])
            .arg(now.date().day(), 2, 10, QChar('0'))
            .arg(mois[now.date().month() - 1])
            .arg(now.date().year()));
}

// ============================================================================
// PDF EXPORT (delegates to Rapport class)
// ============================================================================

void produits::onExporterClicked()
{
    genererRapportAutomatique();
}

void produits::genererRapportAutomatique()
{
    if (m_rapport) {
        m_rapport->genererRapportPDF();
        QString chemin = Rapport::obtenirCheminRapportDefaut();
        QMessageBox::information(m_page, "Succès",
                                 QString("Rapport généré avec succès !\n\nEmplacement :\n%1")
                                     .arg(chemin));
    } else {
        QMessageBox::warning(m_page, "Erreur", "Module de rapport non disponible.");
    }
}

// ============================================================================
// STATISTICS DIALOG
// ============================================================================

void produits::onStatistiquesClicked()
{
    QSqlQuery query(
        "SELECT id, nom, categorie, prix_unitaire, stock, origine, statut "
        "FROM produits ORDER BY nom");
    QList<QSqlRecord> produitsList;
    while (query.next()) produitsList.append(query.record());

    if (produitsList.isEmpty()) {
        QMessageBox::information(m_page, "Statistiques",
                                 "Aucun produit enregistré.");
        return;
    }
    StatistiquesDialog *dialog = new StatistiquesDialog(produitsList, m_page);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->resize(900, 600);
    dialog->exec();
}

// ============================================================================
// CLASSEMENT RENTABILITÉ
// ============================================================================

void produits::onClassementRentabiliteClicked()
{
    afficherClassementRentabilite();
}

void produits::afficherClassementRentabilite()
{
    QSqlQuery q;
    QString sql = R"(
        SELECT id, nom, categorie, prix_unitaire, stock, origine, statut,
               (stock * prix_unitaire) AS chiffre_affaires
        FROM produits
        WHERE statut NOT LIKE '%puis%'
        ORDER BY chiffre_affaires DESC
    )";
    if (!q.exec(sql)) {
        QMessageBox::critical(m_page, "Erreur",
                              "Impossible de charger le classement :\n" + q.lastError().text());
        return;
    }

    QDialog *dialog = new QDialog(m_page);
    dialog->setWindowTitle("📊 Classement des Produits les Plus Rentables");
    dialog->setMinimumSize(900, 500);
    QVBoxLayout *layout = new QVBoxLayout(dialog);

    QLabel *infoLabel = new QLabel(
        "Classement par chiffre d'affaires potentiel (Stock × Prix unitaire).\n"
        "Les plus rentables en premier.");
    infoLabel->setStyleSheet("QLabel { color: #1E5A8E; font-weight: bold; padding: 10px; }");
    layout->addWidget(infoLabel);

    QTableWidget *table = new QTableWidget(dialog);
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels(
        {"Rang","ID","Nom","Catégorie","Prix (TND/kg)","Stock (kg)","CA (TND)","Origine"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    int    row     = 0;
    double totalCA = 0;
    while (q.next()) {
        table->insertRow(row);
        double ca = q.value("chiffre_affaires").toDouble();
        totalCA += ca;

        table->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        table->setItem(row, 1, new QTableWidgetItem(q.value("id").toString()));
        table->setItem(row, 2, new QTableWidgetItem(q.value("nom").toString()));
        table->setItem(row, 3, new QTableWidgetItem(q.value("categorie").toString()));
        table->setItem(row, 4, new QTableWidgetItem(
                                   QString::number(q.value("prix_unitaire").toDouble(), 'f', 2) + " TND/kg"));
        table->setItem(row, 5, new QTableWidgetItem(
                                   QString::number(q.value("stock").toDouble(), 'f', 1) + " kg"));
        QTableWidgetItem *caItem =
            new QTableWidgetItem(QString::number(ca, 'f', 2) + " TND");
        caItem->setTextAlignment(Qt::AlignRight);
        caItem->setFont(QFont("Arial", 10, QFont::Bold));
        table->setItem(row, 6, caItem);
        table->setItem(row, 7, new QTableWidgetItem(q.value("origine").toString()));

        if (row < 3)
            for (int c = 0; c < table->columnCount(); ++c)
                if (table->item(row, c))
                    table->item(row, c)->setBackground(QColor(255, 248, 220));
        ++row;
    }
    layout->addWidget(table);

    QFrame *summary = new QFrame;
    summary->setStyleSheet(
        "QFrame { background-color: #F0F7FA; border-radius: 5px; padding: 10px; }");
    QHBoxLayout *sumLayout = new QHBoxLayout(summary);
    QLabel *totalLabel = new QLabel(
        QString("📈 Total produits rentables : %1\n💰 CA total potentiel : %2 TND")
            .arg(row).arg(QString::number(totalCA, 'f', 2)));
    totalLabel->setStyleSheet("font-size: 12px; font-weight: bold; color: #1E5A8E;");
    QPushButton *closeBtn = new QPushButton("Fermer");
    closeBtn->setFixedWidth(100);
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::accept);
    sumLayout->addWidget(totalLabel);
    sumLayout->addWidget(closeBtn);
    layout->addWidget(summary);

    dialog->setLayout(layout);
    dialog->exec();
    delete dialog;
}

// ============================================================================
// ARCHIVAGE
// ============================================================================

void produits::onArchivageAutomatiqueClicked()
{
    if (QMessageBox::question(
            m_page, "Archivage",
            "Voulez-vous archiver les produits anciens (plus de 10 jours) ?\n"
            "Ils seront déplacés dans l'historique.",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes)
        archiverProduitsAnciens();
}

void produits::creerTableArchive()
{
    QSqlQuery q;
    QString sql = R"(
        BEGIN
            EXECUTE IMMEDIATE 'CREATE TABLE produits_archive (
                id_archive NUMBER GENERATED BY DEFAULT AS IDENTITY PRIMARY KEY,
                produit_id NUMBER,
                nom VARCHAR2(100),
                categorie VARCHAR2(50),
                prix_unitaire NUMBER(10,2),
                stock NUMBER(10,2),
                origine VARCHAR2(100),
                statut VARCHAR2(50),
                date_ajout DATE,
                date_archive DATE,
                raison_archive VARCHAR2(200)
            )';
        EXCEPTION
            WHEN OTHERS THEN
                IF SQLCODE != -955 THEN RAISE; END IF;
        END;
    )";
    if (!q.exec(sql))
        qDebug() << "Table archive creation error:" << q.lastError().text();
}

bool produits::deplacerVersArchive(int produitId, const QString &raison)
{
    QSqlQuery select;
    select.prepare("SELECT id, nom, categorie, prix_unitaire, stock, "
                   "origine, statut, date_ajout FROM produits WHERE id = :id");
    select.bindValue(":id", produitId);
    if (!select.exec() || !select.next()) return false;

    QSqlQuery insert;
    insert.prepare(R"(
        INSERT INTO produits_archive
          (produit_id, nom, categorie, prix_unitaire, stock,
           origine, statut, date_ajout, date_archive, raison_archive)
        VALUES (:id, :nom, :cat, :prix, :stock, :orig, :stat,
                :date_ajout, SYSDATE, :raison)
    )");
    insert.bindValue(":id",        select.value("id").toInt());
    insert.bindValue(":nom",       select.value("nom").toString());
    insert.bindValue(":cat",       select.value("categorie").toString());
    insert.bindValue(":prix",      select.value("prix_unitaire").toDouble());
    insert.bindValue(":stock",     select.value("stock").toDouble());
    insert.bindValue(":orig",      select.value("origine").toString());
    insert.bindValue(":stat",      select.value("statut").toString());
    insert.bindValue(":date_ajout",select.value("date_ajout").toDate());
    insert.bindValue(":raison",    raison);
    if (!insert.exec()) return false;

    QSqlQuery del;
    del.prepare("DELETE FROM produits WHERE id = :id");
    del.bindValue(":id", produitId);
    return del.exec();
}

void produits::archiverProduitsAnciens()
{
    creerTableArchive();
    QDate dateLimite = QDate::currentDate().addDays(-10);

    QSqlQuery select;
    select.prepare("SELECT id, nom, date_ajout, statut FROM produits "
                   "WHERE date_ajout < :limite "
                   "   OR statut LIKE '%puis%' OR statut LIKE '%Expir%'");
    select.bindValue(":limite", dateLimite);
    if (!select.exec()) {
        QMessageBox::critical(m_page, "Erreur",
                              "Impossible de chercher les produits à archiver.");
        return;
    }

    int         count = 0;
    QStringList archived;
    while (select.next()) {
        int     id        = select.value("id").toInt();
        QString nom       = select.value("nom").toString();
        QDate   dateAjout = select.value("date_ajout").toDate();
        QString statut    = select.value("statut").toString();
        QString raison;

        if (statut.contains("puis") || statut.contains("Expir"))
            raison = "Produit épuisé/expiré";
        else if (dateAjout < dateLimite)
            raison = QString("Produit ancien (inactif depuis %1 jours)")
                         .arg(dateAjout.daysTo(QDate::currentDate()));
        else
            continue;

        if (deplacerVersArchive(id, raison)) {
            ++count;
            archived << QString("- %1 (%2)").arg(nom, raison);
        }
    }

    if (count > 0) {
        QMessageBox::information(
            m_page, "Archivage terminé",
            QString("✅ %1 produit(s) archivé(s) :\n\n%2\n\n📁 Disponibles dans l'historique.")
                .arg(count).arg(archived.join("\n")));
        refreshTable();
        updateStatistics();
    } else {
        QMessageBox::information(m_page, "Archivage",
                                 "Aucun produit ancien ou expiré trouvé.");
    }
}

void produits::onVoirArchiveClicked()
{
    afficherHistoriqueArchive();
}

void produits::afficherHistoriqueArchive()
{
    QSqlQuery q;
    if (!q.exec("SELECT id_archive, produit_id, nom, categorie, prix_unitaire, stock, "
                "origine, statut, date_ajout, date_archive, raison_archive "
                "FROM produits_archive ORDER BY date_archive DESC")) {
        if (q.lastError().text().contains("ORA-00942"))
            QMessageBox::information(m_page, "Historique", "Aucun produit archivé.");
        else
            QMessageBox::critical(m_page, "Erreur",
                                  "Impossible de charger l'historique.");
        return;
    }
    if (!q.next()) {
        QMessageBox::information(m_page, "Historique", "Aucun produit archivé.");
        return;
    }
    q.seek(-1);

    QDialog *dialog = new QDialog(m_page);
    dialog->setWindowTitle("📚 Historique des Produits Archivés");
    dialog->setMinimumSize(1100, 600);
    QVBoxLayout *layout = new QVBoxLayout(dialog);

    QLabel *infoLabel = new QLabel(
        "Produits automatiquement archivés (plus disponibles dans la liste principale).");
    infoLabel->setStyleSheet(
        "QLabel { color: #1E5A8E; font-weight: bold; padding: 10px; "
        "background-color: #F0F7FA; border-radius: 5px; }");
    layout->addWidget(infoLabel);

    QTableWidget *table = new QTableWidget(dialog);
    table->setColumnCount(11);
    table->setHorizontalHeaderLabels(
        {"ID Archive","ID Produit","Nom","Catégorie","Prix (TND/kg)","Stock (kg)",
         "Origine","Statut","Date Ajout","Date Archive","Raison"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSortingEnabled(true);

    int row = 0;
    while (q.next()) {
        table->insertRow(row);
        table->setItem(row, 0,
                       new QTableWidgetItem(q.value("id_archive").toString()));
        table->setItem(row, 1,
                       new QTableWidgetItem(q.value("produit_id").toString()));
        table->setItem(row, 2,
                       new QTableWidgetItem(q.value("nom").toString()));
        table->setItem(row, 3,
                       new QTableWidgetItem(q.value("categorie").toString()));
        table->setItem(row, 4,
                       new QTableWidgetItem(
                           QString::number(q.value("prix_unitaire").toDouble(), 'f', 2) + " TND/kg"));
        table->setItem(row, 5,
                       new QTableWidgetItem(
                           QString::number(q.value("stock").toDouble(), 'f', 1) + " kg"));
        table->setItem(row, 6,
                       new QTableWidgetItem(q.value("origine").toString()));

        QString statut = q.value("statut").toString();
        QTableWidgetItem *statItem = new QTableWidgetItem(statut);
        if      (statut.contains("Disponible"))               statItem->setForeground(QColor(0,128,0));
        else if (statut.contains("Attente"))                  statItem->setForeground(QColor(204,136,0));
        else if (statut.contains("puis")||statut.contains("Expir")) statItem->setForeground(QColor(204,0,0));
        table->setItem(row, 7, statItem);

        table->setItem(row, 8,
                       new QTableWidgetItem(
                           q.value("date_ajout").toDate().toString("dd/MM/yyyy")));
        table->setItem(row, 9,
                       new QTableWidgetItem(
                           q.value("date_archive").toDate().toString("dd/MM/yyyy")));

        QString raison = q.value("raison_archive").toString();
        QTableWidgetItem *raisonItem = new QTableWidgetItem(raison);
        if      (raison.contains("épuisé")||raison.contains("expir"))
            raisonItem->setForeground(QColor(204,0,0));
        else if (raison.contains("ancien"))
            raisonItem->setForeground(QColor(204,136,0));
        table->setItem(row, 10, raisonItem);
        ++row;
    }
    layout->addWidget(table);

    // Summary stats
    QSqlQuery stats;
    QString statsText = "📊 Statistiques d'archivage :\n";
    if (stats.exec(
            "SELECT COUNT(*) AS total, "
            "COUNT(CASE WHEN raison_archive LIKE '%ancien%' THEN 1 END) AS anciens, "
            "COUNT(CASE WHEN raison_archive LIKE '%épuisé%' OR raison_archive LIKE '%expir%' THEN 1 END) AS expires, "
            "SUM(stock * prix_unitaire) AS valeur "
            "FROM produits_archive") && stats.next()) {
        statsText =
            QString("📊 Statistiques d'archivage :\n"
                    "├─ Total archivés : %1\n"
                    "├─ Anciens : %2\n"
                    "├─ Épuisés/expirés : %3\n"
                    "└─ Valeur totale : %4 TND")
                .arg(stats.value("total").toInt())
                .arg(stats.value("anciens").toInt())
                .arg(stats.value("expires").toInt())
                .arg(stats.value("valeur").toDouble(), 0, 'f', 2);
    }
    QLabel *statsLabel = new QLabel(statsText);
    statsLabel->setStyleSheet(
        "QLabel { font-size: 11px; font-weight: bold; color: #1E5A8E; }");

    QFrame *summaryFrame = new QFrame;
    summaryFrame->setStyleSheet(
        "QFrame { background-color: #F0F7FA; border-radius: 5px; "
        "padding: 10px; margin-top: 10px; }");
    QHBoxLayout *sumLayout = new QHBoxLayout(summaryFrame);
    sumLayout->addWidget(statsLabel);
    QPushButton *closeBtn = new QPushButton("Fermer");
    closeBtn->setFixedWidth(100);
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::accept);
    QPushButton *exportBtn = new QPushButton("📄 Exporter PDF");
    exportBtn->setFixedWidth(130);
    connect(exportBtn, &QPushButton::clicked, this,
            [this, table]() { exporterHistoriquePDF(table); });
    sumLayout->addWidget(exportBtn);
    sumLayout->addWidget(closeBtn);
    layout->addWidget(summaryFrame);

    dialog->setLayout(layout);
    dialog->exec();
    delete dialog;
}

void produits::exporterHistoriquePDF(QTableWidget *table)
{
    QString path = QFileDialog::getSaveFileName(
        m_page, "Exporter historique PDF",
        "historique_archivage.pdf", "PDF (*.pdf)");
    if (path.isEmpty()) return;

    QString html = R"(
        <!DOCTYPE html><html><head><meta charset='UTF-8'>
        <style>
            body { font-family: Arial; font-size: 10px; margin: 20px; }
            h1 { color: #2c5f2e; text-align: center; border-bottom: 2px solid #2c5f2e; }
            table { width: 100%; border-collapse: collapse; margin-top: 15px; }
            th { background: #2c5f2e; color: white; padding: 8px; text-align: center; }
            td { padding: 6px; border: 1px solid #ccc; }
            tr:nth-child(even) { background: #f2f2f2; }
            .footer { margin-top: 30px; text-align: center; color: #666; font-size: 9px; }
        </style>
        </head><body>
        <h1>Historique des Produits Archivés</h1>
        <p style='text-align:center'>Généré le )"
                   + QDateTime::currentDateTime().toString("dd/MM/yyyy à hh:mm")
                   + R"(</p><table><thead><tr>)";

    for (int col = 0; col < table->columnCount(); ++col)
        html += "<th>" + table->horizontalHeaderItem(col)->text().toHtmlEscaped() + "</th>";
    html += "</tr></thead><tbody>";
    for (int r = 0; r < table->rowCount(); ++r) {
        html += "<tr>";
        for (int col = 0; col < table->columnCount(); ++col) {
            QString text = table->item(r, col) ? table->item(r, col)->text() : "";
            html += "<td>" + text.toHtmlEscaped() + "</td>";
        }
        html += "</tr>";
    }
    html += R"(</tbody></table><div class='footer'>Document généré par Port Manager Pro</div></body></html>)";

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(path);
    printer.setPageOrientation(QPageLayout::Landscape);
    printer.setPageMargins(QMarginsF(15,15,15,15), QPageLayout::Millimeter);
    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);
    QMessageBox::information(m_page, "Export OK",
                             QString("Historique exporté : %1\n%2 produits.")
                                 .arg(path).arg(table->rowCount()));
}

// ============================================================================
// PREDICTION API (GROQ LLM)
// ============================================================================

void produits::setupAIPrediction()
{
    // Lazy-init — called from afficherFenetrePrediction() if needed
    if (!m_networkManager)
        m_networkManager = new QNetworkAccessManager(this);
}

void produits::afficherFenetrePrediction()
{
    setupAIPrediction();

    // Build dialog
    m_predictionDialog = new QDialog(m_page);
    m_predictionDialog->setWindowTitle("Prédiction IA des Produits — Groq LLM");
    m_predictionDialog->setMinimumSize(750, 520);
    m_predictionDialog->setAttribute(Qt::WA_DeleteOnClose);

    QVBoxLayout *mainLayout = new QVBoxLayout(m_predictionDialog);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);

    // Header
    QLabel *header = new QLabel("Analyse IA des Produits");
    header->setStyleSheet(
        "font-size: 16px; font-weight: bold; color: #2c5f2e; "
        "padding: 8px; background-color: #e8f5e9; border-radius: 6px;");
    mainLayout->addWidget(header);

    // Product selector
    QHBoxLayout *selRow = new QHBoxLayout;
    QLabel *selLabel = new QLabel("Produit à analyser :");
    selLabel->setStyleSheet("font-weight: bold;");
    m_productComboBox = new QComboBox(m_predictionDialog);
    m_productComboBox->addItem("Tous les produits", -1);

    QSqlQuery qp("SELECT id, nom FROM produits ORDER BY nom");
    while (qp.next())
        m_productComboBox->addItem(qp.value("nom").toString(), qp.value("id").toInt());

    selRow->addWidget(selLabel);
    selRow->addWidget(m_productComboBox, 1);
    mainLayout->addLayout(selRow);

    // Status label
    m_statusLabel = new QLabel("Prêt. Cliquez sur 'Analyser' pour lancer l'analyse IA.");
    m_statusLabel->setStyleSheet("color: #555; font-style: italic; padding: 4px;");
    mainLayout->addWidget(m_statusLabel);

    // Result area
    m_predictionTextEdit = new QTextEdit(m_predictionDialog);
    m_predictionTextEdit->setReadOnly(true);
    m_predictionTextEdit->setPlaceholderText(
        "Les résultats de l'analyse apparaîtront ici...");
    m_predictionTextEdit->setStyleSheet(
        "background-color: #fafafa; border: 1px solid #c8e6c9; "
        "border-radius: 4px; font-size: 12px;");
    mainLayout->addWidget(m_predictionTextEdit, 1);

    // Buttons row
    QHBoxLayout *btnRow = new QHBoxLayout;
    m_predictButton = new QPushButton("Analyser avec IA");
    m_predictButton->setStyleSheet(
        "QPushButton { background-color: #2c5f2e; color: white; font-weight: bold; "
        "border-radius: 6px; padding: 8px 20px; } "
        "QPushButton:hover { background-color: #1e4020; } "
        "QPushButton:disabled { background-color: #aaa; }");

    QPushButton *closeBtn = new QPushButton("Fermer");
    closeBtn->setStyleSheet(
        "QPushButton { background-color: #9b7535; color: white; font-weight: bold; "
        "border-radius: 6px; padding: 8px 20px; } "
        "QPushButton:hover { background-color: #7a5c2e; }");

    btnRow->addWidget(m_predictButton);
    btnRow->addStretch();
    btnRow->addWidget(closeBtn);
    mainLayout->addLayout(btnRow);

    connect(m_predictButton, &QPushButton::clicked, this, &produits::onPredictionAPI);
    connect(closeBtn, &QPushButton::clicked, m_predictionDialog, &QDialog::accept);

    m_predictionDialog->exec();

    // Reset pointers after dialog closes (WA_DeleteOnClose handles the QDialog itself)
    m_predictionDialog  = nullptr;
    m_predictionTextEdit = nullptr;
    m_predictButton      = nullptr;
    m_productComboBox    = nullptr;
    m_statusLabel        = nullptr;
}

void produits::onPredictionAPI()
{
    // If dialog is not open yet, open it first (shortcut entry-point)
    if (!m_predictionDialog) {
        afficherFenetrePrediction();
        return;
    }

    // ---- build the data context from the DB ----
    QSqlQuery q;
    QString whereClause;
    if (m_productComboBox && m_productComboBox->currentData().toInt() != -1) {
        int id = m_productComboBox->currentData().toInt();
        whereClause = QString(" WHERE id = %1").arg(id);
    }
    QString sql = "SELECT nom, categorie, prix_unitaire, stock, origine, statut "
                  "FROM produits" + whereClause + " ORDER BY nom";
    if (!q.exec(sql)) {
        if (m_statusLabel)
            m_statusLabel->setText("Erreur BDD : " + q.lastError().text());
        return;
    }

    QString dataContext;
    int count = 0;
    while (q.next()) {
        dataContext += QString("- %1 | Catégorie: %2 | Prix: %3 TND/kg | "
                               "Stock: %4 kg | Origine: %5 | Statut: %6\n")
                           .arg(q.value("nom").toString())
                           .arg(q.value("categorie").toString())
                           .arg(q.value("prix_unitaire").toDouble(), 0, 'f', 2)
                           .arg(q.value("stock").toDouble(), 0, 'f', 1)
                           .arg(q.value("origine").toString())
                           .arg(q.value("statut").toString());
        ++count;
    }

    if (count == 0) {
        if (m_predictionTextEdit)
            m_predictionTextEdit->setPlainText("Aucun produit trouvé pour l'analyse.");
        return;
    }

    // ---- build prompt ----
    QString prompt =
        "Tu es un expert en gestion de stocks et en commerce maritime.\n"
        "Voici les données actuelles des produits (poissons/fruits de mer) :\n\n"
        + dataContext +
        "\nAnalyse ces données et fournis :\n"
        "1. Un résumé de l'état global du stock\n"
        "2. Les produits à risque (stock faible ou épuisés)\n"
        "3. Des prédictions sur les tendances de prix pour les 30 prochains jours\n"
        "4. Des recommandations concrètes pour optimiser le stock et les prix\n"
        "5. Une estimation du chiffre d'affaires potentiel si les produits disponibles "
        "sont vendus au prix actuel\n\n"
        "Réponds en français, de façon structurée et professionnelle.";

    // ---- fire the network request ----
    if (m_predictButton) m_predictButton->setEnabled(false);
    if (m_statusLabel)   m_statusLabel->setText("Analyse en cours...");
    if (m_predictionTextEdit) m_predictionTextEdit->setPlainText("");

    setupAIPrediction();  // ensure manager exists

    QUrl apiUrl(PRODUITS_API_URL);
    QNetworkRequest request(apiUrl);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization",
                         QString("Bearer %1").arg(PRODUITS_API_KEY).toUtf8());

    QJsonObject msgUser;
    msgUser["role"]    = "user";
    msgUser["content"] = prompt;

    QJsonObject body;
    body["model"]       = PRODUITS_API_MODEL;
    body["messages"]    = QJsonArray{msgUser};
    body["max_tokens"]  = 1024;
    body["temperature"] = 0.7;

    // Connect manager's finished signal (carries the QNetworkReply* argument) once.
    // Qt::SingleShotConnection (Qt 6.0+) ensures the slot fires exactly once per request.
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &produits::onApiReplyFinished,
            Qt::SingleShotConnection);
    m_networkManager->post(request, QJsonDocument(body).toJson(QJsonDocument::Compact));
}

void produits::onApiReplyFinished(QNetworkReply *reply)
{
    if (m_predictButton) m_predictButton->setEnabled(true);

    if (!reply) return;
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        QString errMsg = "Erreur réseau : " + reply->errorString();
        if (m_statusLabel)        m_statusLabel->setText(errMsg);
        if (m_predictionTextEdit) m_predictionTextEdit->setPlainText(errMsg);
        return;
    }

    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        if (m_statusLabel) m_statusLabel->setText("Réponse API invalide.");
        if (m_predictionTextEdit) m_predictionTextEdit->setPlainText(
            "Impossible de parser la réponse de l'API Groq.\n\nRéponse brute :\n" + data);
        return;
    }

    QJsonObject root = doc.object();
    QString content;
    QJsonArray choices = root["choices"].toArray();
    if (!choices.isEmpty()) {
        content = choices[0].toObject()["message"].toObject()["content"].toString();
    }

    if (content.isEmpty()) {
        if (m_statusLabel) m_statusLabel->setText("Réponse vide de l'API.");
        if (m_predictionTextEdit) m_predictionTextEdit->setPlainText(
            "Aucun contenu retourné par l'API.\n\nRéponse brute :\n" + data);
        return;
    }

    if (m_statusLabel)        m_statusLabel->setText("Analyse terminée.");
    if (m_predictionTextEdit) m_predictionTextEdit->setPlainText(content);
}

QString produits::genererTemplateHTML(const QString &title, const QString &subtitle,
                                      const QString &content, const QString &date,
                                      const QString &ref)
{
    return QString(R"(
<!DOCTYPE html><html><head><meta charset='UTF-8'>
<style>
  body { font-family: Arial, sans-serif; font-size: 11px; margin: 20px; color: #222; }
  h1 { color: #2c5f2e; text-align: center; border-bottom: 2px solid #2c5f2e; padding-bottom: 8px; }
  h2 { color: #9b7535; margin-top: 0; }
  .ref  { color: #777; font-size: 10px; text-align: right; }
  .date { color: #777; font-size: 10px; text-align: center; margin-top: -10px; }
  pre  { white-space: pre-wrap; font-family: Arial; font-size: 11px; }
  .footer { margin-top: 30px; text-align: center; color: #999; font-size: 9px; border-top: 1px solid #ccc; padding-top: 8px; }
</style></head><body>
<h1>%1</h1>
<h2>%2</h2>
<p class='date'>%3</p>
<p class='ref'>Réf : %4</p>
<pre>%5</pre>
<div class='footer'>Document généré par Port Manager Pro</div>
</body></html>
)").arg(title, subtitle, date, ref, content);
}

// ============================================================================
// PriceRangeWidget
// ============================================================================

PriceRangeWidget::PriceRangeWidget(QWidget *parent)
    : QWidget(parent)
    , m_minPrice(0.0)
    , m_maxPrice(100.0)
    , m_avgPrice(50.0)
    , m_markerPos(0.5)
{
    setMinimumHeight(80);
    setMaximumHeight(80);
    m_animation = new QPropertyAnimation(this, "markerPos");
    m_animation->setDuration(800);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
}

void PriceRangeWidget::setMinPrice(double min) { m_minPrice = min; update(); }
void PriceRangeWidget::setMaxPrice(double max) { m_maxPrice = max; update(); }
void PriceRangeWidget::setAvgPrice(double avg)
{
    m_avgPrice = avg;
    if (m_maxPrice > m_minPrice) {
        double pos = (avg - m_minPrice) / (m_maxPrice - m_minPrice);
        m_animation->setEndValue(pos);
        m_animation->start();
    }
}
void PriceRangeWidget::setMarkerPos(double pos) { m_markerPos = pos; update(); }

void PriceRangeWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int margin  = 40;
    int width   = this->width() - margin * 2;
    int height  = this->height() - 20;
    int yCenter = height / 2 + 10;

    QLinearGradient gradient(margin, yCenter, margin + width, yCenter);
    gradient.setColorAt(0.0, QColor(230, 70,  50));
    gradient.setColorAt(0.5, QColor(255, 200, 50));
    gradient.setColorAt(1.0, QColor( 50, 200, 100));
    QRect barRect(margin, yCenter - 6, width, 12);
    painter.fillRect(barRect, gradient);
    painter.setPen(QPen(QColor(255,255,255,100), 1));
    painter.drawRect(barRect);

    painter.setPen(QPen(QColor(100,100,100), 1, Qt::DashLine));
    painter.drawLine(margin,         yCenter-15, margin,         yCenter+15);
    painter.drawLine(margin + width, yCenter-15, margin + width, yCenter+15);

    painter.setPen(QPen(QColor(150,150,150), 1));
    QFont font = painter.font();
    font.setPointSize(9);
    painter.setFont(font);
    painter.drawText(margin - 35, yCenter - 8,
                     QString::number(m_minPrice, 'f', 2) + " TND");
    painter.drawText(margin + width + 5, yCenter - 8,
                     QString::number(m_maxPrice, 'f', 2) + " TND");

    int markerX = margin + static_cast<int>(width * m_markerPos);
    painter.setBrush(QBrush(QColor(255,255,255)));
    painter.setPen(QPen(QColor(0,150,200), 3));
    painter.drawEllipse(markerX - 8, yCenter - 14, 16, 16);
    painter.setPen(QPen(QColor(0,150,200), 2));
    font.setPointSize(10);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(markerX - 30, yCenter - 22,
                     QString::number(m_avgPrice, 'f', 2) + " TND");
    font.setPointSize(8);
    font.setBold(false);
    painter.setFont(font);
    painter.setPen(QPen(QColor(120,120,120), 1));
    painter.drawText(margin,                   yCenter + 20, "Prix Min");
    painter.drawText(margin + width - 30,      yCenter + 20, "Prix Max");
    painter.drawText(margin + width/2 - 40,    yCenter + 20, "Prix Moyen");
}

// ============================================================================
// StockBarWidget
// ============================================================================

StockBarWidget::StockBarWidget(const QSqlRecord &produit, double maxStock,
                               QWidget *parent)
    : QWidget(parent), m_produit(produit), m_maxStock(maxStock), m_barWidth(0)
{
    setMinimumHeight(32);
    setMaximumHeight(32);
    m_animation = new QPropertyAnimation(this, "barWidth");
    m_animation->setDuration(600);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
}

void StockBarWidget::setBarWidth(double width) { m_barWidth = width; update(); }
void StockBarWidget::animateBar()
{
    double ratio = m_produit.value("stock").toDouble() / m_maxStock;
    m_animation->setEndValue(ratio);
    m_animation->start();
}

void StockBarWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int    margin    = 150;
    int    barHeight = 20;
    int    barY      = (height() - barHeight) / 2;
    int    barWidth  = width() - margin - 20;
    QString nom    = m_produit.value("nom").toString();
    double  stock  = m_produit.value("stock").toDouble();
    QString statut = m_produit.value("statut").toString();

    QFont font = painter.font();
    font.setPointSize(10);
    painter.setFont(font);
    painter.setPen(QPen(QColor(100,100,100), 1));
    painter.drawText(5,             barY + 15, nom.left(25));
    painter.drawText(width() - 70, barY + 15,
                     QString::number(stock, 'f', 1) + " kg");

    QColor barColor;
    if      (statut.contains("Disponible")) barColor = QColor(29,  158, 117);
    else if (statut.contains("Attente"))    barColor = QColor(239, 159,  39);
    else                                    barColor = QColor(226,  75,  74);

    painter.fillRect(margin, barY, barWidth, barHeight, QColor(230,230,230));
    int filledWidth = static_cast<int>(barWidth * m_barWidth);
    painter.fillRect(margin, barY, filledWidth, barHeight, barColor);
    painter.setPen(QPen(QColor(200,200,200), 1));
    painter.drawRect(margin, barY, barWidth, barHeight);
}

// ============================================================================
// StatistiquesDialog
// ============================================================================

StatistiquesDialog::StatistiquesDialog(const QList<QSqlRecord> &produitsList,
                                       QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Statistiques des Produits");
    setMinimumSize(900, 650);
    setModal(true);

    for (const QSqlRecord &record : produitsList) {
        Produit p;
        p.nom            = record.value("nom").toString();
        p.categorie      = record.value("categorie").toString();
        p.prixUnitaire   = record.value("prix_unitaire").toDouble();
        p.stockDisponible= record.value("stock").toDouble();
        p.statut         = record.value("statut").toString();
        m_produits.append(p);
    }
    calculateStatistics();
    setupUI();
    setGeometry(QStyle::alignedRect(
        Qt::LeftToRight, Qt::AlignCenter,
        size(), QApplication::primaryScreen()->availableGeometry()));
}

StatistiquesDialog::~StatistiquesDialog() {}

void StatistiquesDialog::calculateStatistics()
{
    m_totalProduits = m_produits.size();
    m_stockTotal = m_valeurTotale = 0.0;
    m_disponibles = m_enAttente = m_epuises = 0;
    m_prixMin = std::numeric_limits<double>::max();
    m_prixMax = 0.0;

    for (const Produit &p : m_produits) {
        m_stockTotal   += p.stockDisponible;
        m_valeurTotale += p.prixUnitaire * p.stockDisponible;
        if (p.prixUnitaire > 0) {
            m_prixMin = qMin(m_prixMin, p.prixUnitaire);
            m_prixMax = qMax(m_prixMax, p.prixUnitaire);
        }
        if      (p.statut.contains("Disponible"))                    ++m_disponibles;
        else if (p.statut.contains("Attente"))                       ++m_enAttente;
        else if (p.statut.contains("puis")||p.statut.contains("Epuis")) ++m_epuises;
    }
    m_prixMoyen = (m_stockTotal > 0) ? m_valeurTotale / m_stockTotal : 0.0;
    if (m_prixMin == std::numeric_limits<double>::max()) m_prixMin = 0.0;
}

void StatistiquesDialog::setupUI()
{
    m_centralWidget = new QWidget(this);
    m_mainLayout    = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setContentsMargins(20,20,20,20);
    m_mainLayout->setSpacing(15);
    m_centralWidget->setStyleSheet("background-color: white;");

    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidget(m_centralWidget);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet(
        "QScrollArea { border: none; background-color: white; }");

    m_mainLayout->addWidget(createHeader());
    QFrame *sep = new QFrame;
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("background-color: #9b7535;");
    sep->setMaximumHeight(3);
    m_mainLayout->addWidget(sep);
    m_mainLayout->addWidget(createKPICards());
    m_mainLayout->addWidget(createChartsSection());
    m_mainLayout->addWidget(createHorizontalBarsSection());
    m_mainLayout->addStretch();
    m_mainLayout->addWidget(createCloseButton());

    QVBoxLayout *dlgLayout = new QVBoxLayout(this);
    dlgLayout->setContentsMargins(0,0,0,0);
    dlgLayout->addWidget(scrollArea);
    setLayout(dlgLayout);
}

QWidget *StatistiquesDialog::createHeader()
{
    QWidget *w = new QWidget;
    w->setStyleSheet("background-color: #9b7535; border-radius: 8px;");
    QVBoxLayout *lay = new QVBoxLayout(w);
    lay->setContentsMargins(15,15,15,15);
    lay->setSpacing(5);

    QHBoxLayout *titleLay = new QHBoxLayout;
    QLabel *icon  = new QLabel("📊");
    icon->setStyleSheet("font-size: 24px;");
    QLabel *title = new QLabel("Statistiques des produits");
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #ffffff;");
    titleLay->addWidget(icon);
    titleLay->addWidget(title);
    titleLay->addStretch();

    QHBoxLayout *badges = new QHBoxLayout;
    auto mkBadge = [](const QString &txt, const QString &bg,
                      const QString &fg) -> QLabel * {
        QLabel *l = new QLabel(txt);
        l->setStyleSheet(QString("background-color: %1; color: %2; "
                                 "padding: 6px 12px; border-radius: 4px; "
                                 "font-weight: bold; font-size: 11px;").arg(bg, fg));
        return l;
    };
    badges->addStretch();
    badges->addWidget(mkBadge(
        QString::number(m_disponibles) + " disponibles", "#E1F5EE", "#0F6E56"));
    badges->addWidget(mkBadge(
        QString::number(m_enAttente)   + " en attente",  "#FAEEDA", "#854F0B"));
    badges->addWidget(mkBadge(
        QString::number(m_epuises)     + " épuisés",     "#FCEBEB", "#A32D2D"));
    titleLay->addLayout(badges);

    QLabel *sub = new QLabel(
        "Smart Fishing Boat — " + QDate::currentDate().toString("dd/MM/yyyy"));
    sub->setStyleSheet("font-size: 12px; color: #f5edd8;");
    lay->addLayout(titleLay);
    lay->addWidget(sub);
    return w;
}

QWidget *StatistiquesDialog::createKPICards()
{
    QWidget *w = new QWidget;
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setSpacing(15);

    auto addCard = [&](const QString &t, const QString &v) {
        QFrame *c = new QFrame;
        c->setStyleSheet(
            "background-color: #F5F5F5; border-radius: 8px; border: 2px solid #9b7535;");
        c->setMinimumHeight(100);
        QVBoxLayout *l = new QVBoxLayout(c);
        l->setContentsMargins(15,15,15,15);
        l->setSpacing(8);
        QLabel *tl = new QLabel(t);
        tl->setStyleSheet("font-size: 11px; color: #95A5A6; font-weight: 500;");
        QLabel *vl = new QLabel(v);
        vl->setStyleSheet("font-size: 22px; font-weight: bold; color: #2C3E50;");
        l->addWidget(tl); l->addWidget(vl); l->addStretch();
        return c;
    };
    lay->addWidget(addCard("Total produits",   QString::number(m_totalProduits)));
    lay->addWidget(addCard("Stock total",      QString::number(m_stockTotal, 'f', 2)    + " kg"));
    lay->addWidget(addCard("Valeur totale",    QString::number(m_valeurTotale, 'f', 2)  + " TND"));
    lay->addWidget(addCard("Prix moyen",       QString::number(m_prixMoyen, 'f', 2)     + " TND/kg"));
    return w;
}

QWidget *StatistiquesDialog::createChartsSection()
{
    QWidget *w = new QWidget;
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->setSpacing(15);

    // Bar chart
    QChart *barChart = new QChart;
    barChart->setTitle("Prix unitaire par produit (TND/kg)");
    barChart->setAnimationOptions(QChart::SeriesAnimations);
    barChart->setBackgroundBrush(QBrush(Qt::white));
    barChart->legend()->setVisible(false);

    QBarSeries *barSeries = new QBarSeries;
    QBarSet    *barSet    = new QBarSet("Prix");
    QStringList categories;
    for (const Produit &p : m_produits) { *barSet << p.prixUnitaire; categories << p.nom; }
    barSet->setColor(QColor("#1D9E75"));
    barSeries->append(barSet);
    barChart->addSeries(barSeries);

    QBarCategoryAxis *axisX = new QBarCategoryAxis;
    axisX->append(categories);
    axisX->setLabelsColor(QColor("#7F8C8D"));
    barChart->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis;
    axisY->setLabelsColor(QColor("#7F8C8D"));
    barChart->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);

    QChartView *barView = new QChartView(barChart);
    barView->setRenderHint(QPainter::Antialiasing);
    barView->setMinimumHeight(280);

    // Pie chart
    QChart *pieChart = new QChart;
    pieChart->setTitle("Répartition des statuts");
    pieChart->setAnimationOptions(QChart::SeriesAnimations);
    QPieSeries *pieSeries = new QPieSeries;
    pieSeries->append("Disponible", m_disponibles)->setColor(QColor("#1D9E75"));
    pieSeries->append("En Attente", m_enAttente)->setColor(QColor("#EF9F27"));
    pieSeries->append("Épuisé",     m_epuises)->setColor(QColor("#E24B4A"));
    pieSeries->setHoleSize(0.5);
    pieChart->addSeries(pieSeries);
    pieChart->legend()->setVisible(false);

    QChartView *pieView = new QChartView(pieChart);
    pieView->setRenderHint(QPainter::Antialiasing);
    pieView->setMinimumHeight(280);

    // Manual legend
    QWidget *legW = new QWidget;
    QVBoxLayout *legL = new QVBoxLayout(legW);
    legL->setContentsMargins(10,0,0,0);
    auto addLeg = [&](const QString &color, const QString &text, int count) {
        QHBoxLayout *h = new QHBoxLayout;
        QLabel *dot = new QLabel("●");
        dot->setStyleSheet("color: " + color + "; font-size: 12px;");
        QLabel *txt = new QLabel(
            QString("%1: %2 (%3%)")
                .arg(text).arg(count)
                .arg(m_totalProduits > 0 ? count * 100 / m_totalProduits : 0));
        txt->setStyleSheet("font-size: 11px; color: #2C3E50;");
        h->addWidget(dot); h->addWidget(txt); h->addStretch();
        legL->addLayout(h);
    };
    addLeg("#1D9E75", "Disponible", m_disponibles);
    addLeg("#EF9F27", "En Attente", m_enAttente);
    addLeg("#E24B4A", "Épuisé",     m_epuises);
    legL->addStretch();

    QVBoxLayout *pieCol = new QVBoxLayout;
    pieCol->addWidget(pieView);
    pieCol->addWidget(legW);

    lay->addWidget(barView, 1);
    lay->addLayout(pieCol, 1);
    return w;
}

QWidget *StatistiquesDialog::createHorizontalBarsSection()
{
    QWidget *w = new QWidget;
    QHBoxLayout *main = new QHBoxLayout(w);
    main->setSpacing(15);

    // ── Stock bars ──────────────────────────────────────────────────────────
    QWidget *stockW = new QWidget;
    QVBoxLayout *stockL = new QVBoxLayout(stockW);
    stockL->setContentsMargins(12,12,12,12);
    stockL->setSpacing(10);
    QLabel *title = new QLabel("Stock disponible par produit (kg)");
    title->setStyleSheet(
        "font-size: 12px; font-weight: bold; color: #9b7535; "
        "border-bottom: 2px solid #9b7535; padding-bottom: 8px;");
    stockL->addWidget(title);

    QVector<Produit> sorted = m_produits;
    std::sort(sorted.begin(), sorted.end(),
              [](const Produit &a, const Produit &b){
                  return a.stockDisponible > b.stockDisponible; });
    double maxStock = sorted.isEmpty() ? 1.0 : sorted[0].stockDisponible;
    if (maxStock == 0) maxStock = 1.0;

    for (const Produit &p : sorted) {
        QHBoxLayout *item = new QHBoxLayout;
        item->setSpacing(8);
        QLabel *name = new QLabel(p.nom);
        name->setStyleSheet(
            "font-size: 11px; color: #2C3E50; min-width: 80px;");
        name->setMaximumWidth(100);
        QProgressBar *bar = new QProgressBar;
        bar->setMaximum(100);
        bar->setValue(static_cast<int>((p.stockDisponible / maxStock) * 100));
        bar->setMaximumHeight(6);
        bar->setStyleSheet(
            "QProgressBar { border: none; background-color: #ECF0F1; border-radius: 3px; } "
            "QProgressBar::chunk { background-color: " + getStatusColorHex(p.statut)
            + "; border-radius: 3px; }");
        QLabel *stockVal = new QLabel(
            QString::number(p.stockDisponible, 'f', 2) + " kg");
        stockVal->setStyleSheet(
            "font-size: 11px; color: #7F8C8D; min-width: 50px;");
        stockVal->setAlignment(Qt::AlignRight);
        item->addWidget(name); item->addWidget(bar, 1); item->addWidget(stockVal);
        stockL->addLayout(item);
    }
    stockL->addStretch();
    QFrame *stockFrame = new QFrame;
    stockFrame->setLayout(stockL);
    stockFrame->setStyleSheet(
        "background-color: #F5F5F5; border-radius: 8px; border: 2px solid #c49a45;");

    // ── Right column ─────────────────────────────────────────────────────────
    QVBoxLayout *right = new QVBoxLayout;
    right->setSpacing(15);

    // Price analysis
    QWidget *priceW = new QWidget;
    QVBoxLayout *priceL = new QVBoxLayout(priceW);
    priceL->setContentsMargins(12,12,12,12);
    QLabel *priceTitle = new QLabel("Analyse des prix");
    priceTitle->setStyleSheet(
        "font-size: 12px; font-weight: bold; color: #9b7535; "
        "border-bottom: 2px solid #9b7535; padding-bottom: 8px;");
    priceL->addWidget(priceTitle);
    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(8);
    grid->addWidget(new QLabel(
                        QString("Min: %1 TND/kg").arg(m_prixMin,0,'f',2)), 0, 0);
    grid->addWidget(new QLabel(
                        QString("Max: %1 TND/kg").arg(m_prixMax,0,'f',2)), 0, 1);
    grid->addWidget(new QLabel(
                        QString("Moyen: %1 TND/kg").arg(m_prixMoyen,0,'f',2)), 1, 0, 1, 2);
    priceL->addLayout(grid);
    if (m_prixMax > m_prixMin && m_prixMax > 0) {
        QProgressBar *range = new QProgressBar;
        range->setMaximum(100);
        double pct = ((m_prixMoyen - m_prixMin) / (m_prixMax - m_prixMin)) * 100.0;
        range->setValue(static_cast<int>(pct));
        range->setMaximumHeight(8);
        range->setStyleSheet(
            "QProgressBar { border: 1px solid #D0D0D0; background-color: #ECF0F1; "
            "border-radius: 4px; } "
            "QProgressBar::chunk { background-color: #1D9E75; border-radius: 4px; }");
        priceL->addWidget(range);
    }
    priceL->addStretch();
    QFrame *priceFrame = new QFrame;
    priceFrame->setLayout(priceL);
    priceFrame->setStyleSheet(
        "background-color: #F5F5F5; border-radius: 8px; border: 2px solid #c49a45;");
    priceFrame->setMaximumHeight(130);
    right->addWidget(priceFrame);

    // Value bars
    QWidget *valueW = new QWidget;
    QVBoxLayout *valueL = new QVBoxLayout(valueW);
    valueL->setContentsMargins(12,12,12,12);
    QLabel *valueTitle = new QLabel("Valeur du stock par produit (TND)");
    valueTitle->setStyleSheet(
        "font-size: 12px; font-weight: bold; color: #9b7535; "
        "border-bottom: 2px solid #9b7535; padding-bottom: 8px;");
    valueL->addWidget(valueTitle);

    QVector<Produit> sortedVal = m_produits;
    std::sort(sortedVal.begin(), sortedVal.end(),
              [](const Produit &a, const Produit &b){
                  return (a.prixUnitaire * a.stockDisponible)
                       > (b.prixUnitaire * b.stockDisponible); });
    double maxVal = 0;
    for (const Produit &p : sortedVal)
        maxVal = qMax(maxVal, p.prixUnitaire * p.stockDisponible);
    if (maxVal == 0) maxVal = 1.0;

    for (const Produit &p : sortedVal) {
        double val = p.prixUnitaire * p.stockDisponible;
        QHBoxLayout *item = new QHBoxLayout;
        item->setSpacing(8);
        QLabel *name = new QLabel(p.nom);
        name->setStyleSheet(
            "font-size: 11px; color: #2C3E50; min-width: 80px;");
        name->setMaximumWidth(100);
        QProgressBar *bar = new QProgressBar;
        bar->setMaximum(100);
        bar->setValue(static_cast<int>((val / maxVal) * 100));
        bar->setMaximumHeight(5);
        bar->setStyleSheet(
            "QProgressBar { border: none; background-color: #ECF0F1; border-radius: 2px; } "
            "QProgressBar::chunk { background-color: #378ADD; border-radius: 2px; }");
        QLabel *valLabel = new QLabel(QString::number(val, 'f', 2) + " TND");
        valLabel->setStyleSheet("font-size: 11px; color: #7F8C8D; min-width: 50px;");
        valLabel->setAlignment(Qt::AlignRight);
        item->addWidget(name); item->addWidget(bar, 1); item->addWidget(valLabel);
        valueL->addLayout(item);
    }
    valueL->addStretch();
    QFrame *valueFrame = new QFrame;
    valueFrame->setLayout(valueL);
    valueFrame->setStyleSheet(
        "background-color: #F5F5F5; border-radius: 8px; border: 2px solid #c49a45;");
    right->addWidget(valueFrame);

    main->addWidget(stockFrame, 1);
    main->addLayout(right,      1);
    return w;
}

QWidget *StatistiquesDialog::createCloseButton()
{
    QPushButton *btn = new QPushButton("Fermer");
    btn->setStyleSheet(
        "QPushButton { background-color: #9b7535; color: white; border-radius: 8px; "
        "padding: 8px 32px; font-weight: bold; font-size: 12px; border: none; } "
        "QPushButton:hover   { background-color: #7a5c2e; } "
        "QPushButton:pressed { background-color: #6a4c20; }");
    btn->setMinimumWidth(100);
    btn->setMaximumWidth(150);
    connect(btn, &QPushButton::clicked, this, &QDialog::accept);
    QWidget *w = new QWidget;
    QHBoxLayout *lay = new QHBoxLayout(w);
    lay->addStretch(); lay->addWidget(btn); lay->addStretch();
    return w;
}

QColor StatistiquesDialog::getStatusColor(const QString &statut)
{
    if (statut.contains("Disponible"))                            return QColor("#1D9E75");
    if (statut.contains("Attente"))                              return QColor("#EF9F27");
    if (statut.contains("puis") || statut.contains("Epuis"))     return QColor("#E24B4A");
    return QColor("#95A5A6");
}

QString StatistiquesDialog::getStatusColorHex(const QString &statut)
{
    if (statut.contains("Disponible"))                            return "#1D9E75";
    if (statut.contains("Attente"))                              return "#EF9F27";
    if (statut.contains("puis") || statut.contains("Epuis"))     return "#E24B4A";
    return "#95A5A6";
}
