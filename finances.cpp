#include "finances.h"
#include "ArchiveClient.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QFileDialog>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QProgressBar>
#include <QPushButton>

// ============================================================
//  HELPERS — convert UI display values ↔ DB values
// ============================================================
static QString uiTypeToDb(const QString& t) {
    return t.contains("Recette") ? "Recette" : "Depense";
}
static QString dbTypeToUi(const QString& t) {
    return t == "Recette" ? "📈 Recette" : "📉 Dépense";
}
static QString uiStatutToDb(const QString& s) {
    if (s.contains("Achev"))   return "Validee";
    if (s.contains("attente")) return "En_attente";
    return "Annulee";
}
static QString dbStatutToUi(const QString& s) {
    if (s == "Validee")    return "✅ Achevée";
    if (s == "En_attente") return "⏳ En attente";
    return "❌ Annulée";
}

// ============================================================
//  CONSTRUCTOR
//  Does NOT call setupUi — the page already exists inside the
//  employees stacked widget.  Call setPage() right after new.
// ============================================================
finances::finances(QWidget *parent)
    : QWidget(parent)
    , m_mode(PanelMode::ADD)
    , m_currentEditingRow(-1)
    , m_currentEditingId(-1)
    // member pointers are null until setPage() is called
    , m_tableTransactions(nullptr)
    , m_btnAjouter(nullptr)
    , m_btnSupprimer(nullptr)
    , m_btnModifier(nullptr)
    , m_btnRenouveler(nullptr)
    , m_btnExporterPdf(nullptr)
    , m_btnStatistiques(nullptr)
    , m_btnResetFiltres(nullptr)
    , m_btnArchiver(nullptr)
    , m_editTitre(nullptr)
    , m_editMontant(nullptr)
    , m_editDescription(nullptr)
    , m_dateEdit(nullptr)
    , m_comboType(nullptr)
    , m_comboSousType(nullptr)
    , m_comboStatut(nullptr)
    , m_comboIdEntite(nullptr)
    , m_groupBoxAjout(nullptr)
    , m_labelTotalCount(nullptr)
    , m_labelRecettesValue(nullptr)
    , m_labelDepensesValue(nullptr)
    , m_labelBalanceValue(nullptr)
{
    // DB connection is already established by the employees window before
    // this controller is created, so no connection check is needed here.
}

finances::~finances() {}

// ============================================================
//  SET PAGE
//  Locates all needed child widgets by their _f-suffixed names,
//  then wires up signals/slots.
// ============================================================
void finances::setPage(QWidget *page)
{
    if (!page) return;

    // ── Resolve widget pointers ───────────────────────────────────────
    m_tableTransactions = page->findChild<QTableWidget*>("tableWidget_transactions_f");
    m_btnAjouter        = page->findChild<QPushButton*>("pushButton_ajouter_f");
    m_btnSupprimer      = page->findChild<QPushButton*>("pushButton_supprimer_f");
    m_btnModifier       = page->findChild<QPushButton*>("pushButton_modifier_f");
    m_btnRenouveler     = page->findChild<QPushButton*>("pushButton_renouveler_f");
    m_btnExporterPdf    = page->findChild<QPushButton*>("pushButton_exporter_pdf_f");
    m_btnStatistiques   = page->findChild<QPushButton*>("pushButton_statistiques_f");
    m_btnResetFiltres   = page->findChild<QPushButton*>("pushButton_reset_filtres_f");
    m_btnArchiver       = page->findChild<QPushButton*>("pushButton_archiver_f");

    m_editTitre         = page->findChild<QLineEdit*>("lineEdit_titre_add_f");
    m_editMontant       = page->findChild<QLineEdit*>("lineEdit_montant_add_f");
    m_editDescription   = page->findChild<QLineEdit*>("lineEdit_description_add_f");

    m_dateEdit          = page->findChild<QDateEdit*>("dateEdit_add_f");

    m_comboType         = page->findChild<QComboBox*>("comboBox_type_add_f");
    m_comboSousType     = page->findChild<QComboBox*>("comboBox_sous_type_add_f");
    m_comboStatut       = page->findChild<QComboBox*>("comboBox_statut_add_f");
    m_comboIdEntite     = page->findChild<QComboBox*>("comboBox_id_entite_f");

    m_groupBoxAjout     = page->findChild<QGroupBox*>("groupBox_ajout_f");

    m_labelTotalCount    = page->findChild<QLabel*>("label_total_count_f");
    m_labelRecettesValue = page->findChild<QLabel*>("label_recettes_value_f");
    m_labelDepensesValue = page->findChild<QLabel*>("label_depenses_value_f");
    m_labelBalanceValue  = page->findChild<QLabel*>("label_balance_value_f");

    // ── Warn about any missing widget (helpful during development) ────
#define WARN_IF_NULL(ptr, name) \
    if (!(ptr)) qWarning() << "finances::setPage — widget not found:" << (name);
    WARN_IF_NULL(m_tableTransactions, "tableWidget_transactions_f")
    WARN_IF_NULL(m_btnAjouter,        "pushButton_ajouter_f")
    WARN_IF_NULL(m_btnSupprimer,      "pushButton_supprimer_f")
    WARN_IF_NULL(m_btnModifier,       "pushButton_modifier_f")
    WARN_IF_NULL(m_btnExporterPdf,    "pushButton_exporter_pdf_f")
    WARN_IF_NULL(m_btnStatistiques,   "pushButton_statistiques_f")
    WARN_IF_NULL(m_btnResetFiltres,   "pushButton_reset_filtres_f")
    WARN_IF_NULL(m_btnArchiver,       "pushButton_archiver_f")
    WARN_IF_NULL(m_editTitre,         "lineEdit_titre_add_f")
    WARN_IF_NULL(m_editMontant,       "lineEdit_montant_add_f")
    WARN_IF_NULL(m_editDescription,   "lineEdit_description_add_f")
    WARN_IF_NULL(m_dateEdit,          "dateEdit_add_f")
    WARN_IF_NULL(m_comboType,         "comboBox_type_add_f")
    WARN_IF_NULL(m_comboSousType,     "comboBox_sous_type_add_f")
    WARN_IF_NULL(m_comboStatut,       "comboBox_statut_add_f")
    WARN_IF_NULL(m_comboIdEntite,     "comboBox_id_entite_f")
    WARN_IF_NULL(m_groupBoxAjout,     "groupBox_ajout_f")
    WARN_IF_NULL(m_labelTotalCount,   "label_total_count_f")
    WARN_IF_NULL(m_labelRecettesValue,"label_recettes_value_f")
    WARN_IF_NULL(m_labelDepensesValue,"label_depenses_value_f")
    WARN_IF_NULL(m_labelBalanceValue, "label_balance_value_f")
#undef WARN_IF_NULL

    // ── Wire signals/slots ────────────────────────────────────────────
    if (m_tableTransactions)
        connect(m_tableTransactions, &QTableWidget::itemSelectionChanged,
                this, &finances::onTableSelectionChanged);

    if (m_btnAjouter)
        connect(m_btnAjouter,   &QPushButton::clicked, this, &finances::onEnregistrerClicked);
    if (m_btnSupprimer)
        connect(m_btnSupprimer, &QPushButton::clicked, this, &finances::onSupprimerClicked);
    if (m_btnModifier)
        connect(m_btnModifier,  &QPushButton::clicked, this, &finances::onAnnulerClicked);
    if (m_btnExporterPdf)
        connect(m_btnExporterPdf,  &QPushButton::clicked, this, &finances::onExporterExcelClicked);
    if (m_btnStatistiques)
        connect(m_btnStatistiques, &QPushButton::clicked, this, &finances::onStatistiquesClicked);
    if (m_btnResetFiltres)
        connect(m_btnResetFiltres, &QPushButton::clicked, []() { qDebug() << "Reset"; });
    if (m_btnArchiver)
        connect(m_btnArchiver, &QPushButton::clicked, this, &finances::onArchiverClicked);
    if (m_comboSousType)
        connect(m_comboSousType, &QComboBox::currentTextChanged,
                this, &finances::onSousTypeChanged);

    loadTransactions();
    switchToAddMode();
}

// ============================================================
//  LOAD — SELECT from DB and fill the table
// ============================================================
void finances::loadTransactions()
{
    if (!m_tableTransactions) return;

    m_tableTransactions->blockSignals(true);
    m_tableTransactions->setRowCount(0);

    QSqlQuery query;
    // DB result columns:
    // 0=ID_TRANS  1=TITRE      2=DATE_TRANS  3=TYPE_TRANS  4=MONTANT
    // 5=SOUS_TYPE 6=DESCRIPTION 7=STATUT
    // 8=entity ID: whichever of ID_EMP / ID_PROD / ID_BAT is set
    query.prepare(
        "SELECT ID_TRANS, TITRE, DATE_TRANS, TYPE_TRANS, MONTANT, "
        "       SOUS_TYPE, DESCRIPTION, STATUT, "
        "       NVL(ID_EMP, NVL(ID_PROD, ID_BAT)) AS ID_ENTITE, "
        "       IS_ARCHIVED "
        "FROM TRANSACTIONS "
        "ORDER BY DATE_TRANS DESC"
        );

    if (!query.exec()) {
        m_tableTransactions->blockSignals(false);
        QMessageBox::critical(this, "Erreur DB",
                              "Erreur lors du chargement:\n" + query.lastError().text());
        return;
    }

    while (query.next()) {
        int row = m_tableTransactions->rowCount();
        m_tableTransactions->insertRow(row);

        int     id          = query.value(0).toInt();
        QString titre       = query.value(1).toString();
        QDate   date        = query.value(2).toDate();
        QString type_trans  = query.value(3).toString();
        double  montant     = query.value(4).toDouble();
        QString sous_type   = query.value(5).toString();
        QString description = query.value(6).toString();
        QString statut      = query.value(7).toString();
        QString id_entite   = query.value(8).isNull()
                                ? ""
                                : query.value(8).toString();
        bool    archived    = query.value(9).toInt() == 1;

        // Col 0: ID — invisible PK carrier, read-only
        auto* itemId = new QTableWidgetItem(QString::number(id));
        itemId->setFlags(itemId->flags() & ~Qt::ItemIsEditable);
        m_tableTransactions->setItem(row, 0, itemId);

        // UI column order: 0=ID | 1=Titre | 2=Date | 3=Montant | 4=Type
        //                  5=Sous Type | 6=Statut | 7=Description | 8=Entité
        m_tableTransactions->setItem(row, 1, new QTableWidgetItem(titre));
        m_tableTransactions->setItem(row, 2, new QTableWidgetItem(date.toString("dd/MM/yyyy")));
        m_tableTransactions->setItem(row, 3, new QTableWidgetItem(QString::number(montant, 'f', 2) + " TND"));
        m_tableTransactions->setItem(row, 4, new QTableWidgetItem(dbTypeToUi(type_trans)));
        m_tableTransactions->setItem(row, 5, new QTableWidgetItem(sous_type));
        m_tableTransactions->setItem(row, 6, new QTableWidgetItem(dbStatutToUi(statut)));
        m_tableTransactions->setItem(row, 7, new QTableWidgetItem(description));

        // Col 8: Entité — stores the raw entity ID for edit-mode sync
        auto* itemEntite = new QTableWidgetItem(id_entite);
        itemEntite->setFlags(itemEntite->flags() & ~Qt::ItemIsEditable);
        m_tableTransactions->setItem(row, 8, itemEntite);

        // Grey background for archived rows — visual indicator
        if (archived) {
            for (int col = 0; col < m_tableTransactions->columnCount(); ++col) {
                auto* cell = m_tableTransactions->item(row, col);
                if (cell) cell->setBackground(QColor("#E0E0E0"));
            }
        }
    }

    m_tableTransactions->resizeColumnsToContents();
    m_tableTransactions->blockSignals(false);

    updateStats();
}

// ============================================================
//  STATS
// ============================================================
void finances::updateStats()
{
    QSqlQuery q;

    q.exec("SELECT COUNT(*) FROM TRANSACTIONS");
    if (q.next() && m_labelTotalCount)
        m_labelTotalCount->setText(QString::number(q.value(0).toInt()));

    q.exec("SELECT NVL(SUM(MONTANT),0) FROM TRANSACTIONS WHERE TYPE_TRANS='Recette'");
    double recettes = 0;
    if (q.next()) recettes = q.value(0).toDouble();
    if (m_labelRecettesValue)
        m_labelRecettesValue->setText(QString::number(recettes, 'f', 2) + " TND");

    q.exec("SELECT NVL(SUM(MONTANT),0) FROM TRANSACTIONS WHERE TYPE_TRANS='Depense'");
    double depenses = 0;
    if (q.next()) depenses = q.value(0).toDouble();
    if (m_labelDepensesValue)
        m_labelDepensesValue->setText(QString::number(depenses, 'f', 2) + " TND");

    if (m_labelBalanceValue)
        m_labelBalanceValue->setText(QString::number(recettes - depenses, 'f', 2) + " TND");
}

// ============================================================
//  SWITCH TO ADD MODE
// ============================================================
void finances::switchToAddMode()
{
    m_mode = PanelMode::ADD;
    m_currentEditingRow = -1;
    m_currentEditingId  = -1;

    if (m_editTitre)       m_editTitre->clear();
    if (m_dateEdit)        m_dateEdit->setDate(QDate::currentDate());
    if (m_comboType)       m_comboType->setCurrentIndex(0);
    if (m_editMontant)     m_editMontant->clear();
    if (m_comboSousType)   m_comboSousType->setCurrentIndex(0);
    if (m_editDescription) m_editDescription->clear();
    if (m_comboStatut)     m_comboStatut->setCurrentIndex(0);

    if (m_groupBoxAjout)   m_groupBoxAjout->setTitle("➕ Ajouter une Transaction");
    if (m_btnAjouter)      m_btnAjouter->setText("✅ Enregistrer");
    if (m_btnRenouveler)   m_btnRenouveler->setVisible(false);
    if (m_btnSupprimer)    m_btnSupprimer->setVisible(false);
    if (m_btnModifier)     m_btnModifier->setVisible(false);

    if (m_tableTransactions) {
        m_tableTransactions->blockSignals(true);
        m_tableTransactions->clearSelection();
        m_tableTransactions->blockSignals(false);
    }

    updatePanelStyle();
}

// ============================================================
//  SWITCH TO EDIT MODE
// ============================================================
void finances::switchToEditMode(int row)
{
    if (!m_tableTransactions) return;
    if (row < 0 || row >= m_tableTransactions->rowCount()) return;

    m_mode = PanelMode::EDIT;
    m_currentEditingRow = row;
    m_currentEditingId  = m_tableTransactions->item(row, 0)->text().toInt();

    // Col 1: Titre
    if (m_editTitre)
        m_editTitre->setText(m_tableTransactions->item(row, 1)->text());

    // Col 2: Date
    QDate date = QDate::fromString(
        m_tableTransactions->item(row, 2)->text(), "dd/MM/yyyy");
    if (date.isValid() && m_dateEdit) m_dateEdit->setDate(date);

    // Col 3: Montant
    if (m_editMontant) {
        QString montantStr = m_tableTransactions->item(row, 3)->text();
        montantStr.remove(" TND");
        m_editMontant->setText(montantStr);
    }

    // Col 4: Type
    if (m_comboType) {
        QString type = m_tableTransactions->item(row, 4)->text();
        m_comboType->setCurrentIndex(type.contains("Recette") ? 0 : 1);
    }

    // Col 5: Sous Type — set first so onSousTypeChanged fires and populates the entity combo
    if (m_comboSousType) {
        QString sous_type = m_tableTransactions->item(row, 5)->text();
        int sousTypeIdx = m_comboSousType->findText(sous_type);
        m_comboSousType->setCurrentIndex(sousTypeIdx >= 0 ? sousTypeIdx : 0);
    }

    // Col 8: Entité ID — sync the entity combo after it has been populated
    if (m_comboIdEntite) {
        QString entiteId = m_tableTransactions->item(row, 8)->text();
        if (!entiteId.isEmpty()) {
            int entiteIdx = m_comboIdEntite->findText(entiteId);
            if (entiteIdx >= 0)
                m_comboIdEntite->setCurrentIndex(entiteIdx);
        }
    }

    // Col 6: Statut
    if (m_comboStatut) {
        QString statut = m_tableTransactions->item(row, 6)->text();
        int statutIdx = 0;
        if (statut.contains("attente")) statutIdx = 1;
        else if (statut.contains("Annul")) statutIdx = 2;
        m_comboStatut->setCurrentIndex(statutIdx);
    }

    // Col 7: Description
    if (m_editDescription)
        m_editDescription->setText(m_tableTransactions->item(row, 7)->text());

    if (m_groupBoxAjout)  m_groupBoxAjout->setTitle("✏️ Modifier la Transaction");
    if (m_btnAjouter)     m_btnAjouter->setText("💾 Sauvegarder");
    if (m_btnSupprimer)   m_btnSupprimer->setVisible(true);
    if (m_btnModifier) {
        m_btnModifier->setVisible(true);
        m_btnModifier->setText("↩️ Annuler");
    }

    updatePanelStyle();
}

// ============================================================
//  PANEL STYLE
// ============================================================
void finances::updatePanelStyle()
{
    if (!m_groupBoxAjout) return;
    m_groupBoxAjout->setProperty(
        "state", m_mode == PanelMode::ADD ? "success" : "warning");
    m_groupBoxAjout->style()->unpolish(m_groupBoxAjout);
    m_groupBoxAjout->style()->polish(m_groupBoxAjout);
}

// ============================================================
//  TABLE SELECTION CHANGED
// ============================================================
void finances::onTableSelectionChanged()
{
    if (!m_tableTransactions) return;
    QList<QTableWidgetItem*> sel = m_tableTransactions->selectedItems();
    if (sel.isEmpty()) {
        switchToAddMode();
    } else {
        int row = m_tableTransactions->currentRow();
        if (row >= 0) switchToEditMode(row);
    }
}

// ============================================================
//  ENREGISTRER — INSERT or UPDATE
// ============================================================
void finances::onEnregistrerClicked()
{
    QString titre = m_editTitre ? m_editTitre->text().trimmed() : QString();
    if (titre.isEmpty()) {
        QMessageBox::warning(this, "Champ requis", "Veuillez entrer un titre.");
        return;
    }

    QString montantStr = m_editMontant ? m_editMontant->text().trimmed() : QString();
    bool ok;
    double montant = montantStr.toDouble(&ok);
    if (montantStr.isEmpty() || !ok || montant <= 0) {
        QMessageBox::warning(this, "Valeur invalide",
                             "Le montant doit être un nombre positif. Ex: 1500.00");
        return;
    }

    QString type_trans  = m_comboType      ? uiTypeToDb(m_comboType->currentText())     : "Depense";
    QString sous_type   = m_comboSousType  ? m_comboSousType->currentText()             : QString();
    QString description = m_editDescription? m_editDescription->text().trimmed()        : QString();
    QString statut      = m_comboStatut    ? uiStatutToDb(m_comboStatut->currentText()) : "En_attente";
    QDate   date        = m_dateEdit       ? m_dateEdit->date()                         : QDate::currentDate();

    // Resolve entity ID — typed-null QVariant(Int) if "Autre" or combo disabled.
    // IMPORTANT: a plain QVariant() has UnknownType — Oracle ODBC sends it as
    // BINARY, causing ORA-00932. QVariant(QMetaType::fromType<int>()) is a proper NULL NUMBER.
    QVariant id_emp  = QVariant(QMetaType::fromType<int>());
    QVariant id_prod = QVariant(QMetaType::fromType<int>());
    QVariant id_bat  = QVariant(QMetaType::fromType<int>());
    if (m_comboIdEntite && m_comboIdEntite->isEnabled() && m_comboIdEntite->count() > 0) {
        int entityId = m_comboIdEntite->currentData().toInt();
        if      (sous_type == "Salaire") id_emp  = entityId;
        else if (sous_type == "Frigou")  id_prod = entityId;
        else if (sous_type == "Quai")    id_bat  = entityId;
    }

    if (m_mode == PanelMode::ADD) {
        QSqlQuery query;
        // TO_DATE() is required: binding QDate directly via ODBC to Oracle is
        // unreliable (driver may encode it as BINARY). Pass as 'YYYY-MM-DD' string.
        query.prepare(
            "INSERT INTO TRANSACTIONS "
            "(TITRE, TYPE_TRANS, SOUS_TYPE, MONTANT, DATE_TRANS, STATUT, DESCRIPTION, "
            " ID_EMP, ID_PROD, ID_BAT) "
            "VALUES (:titre, :type, :sous_type, :montant, TO_DATE(:date,'YYYY-MM-DD'), "
            "        :statut, :description, :id_emp, :id_prod, :id_bat)"
            );
        query.bindValue(":titre",       titre);
        query.bindValue(":type",        type_trans);
        query.bindValue(":sous_type",   sous_type);
        query.bindValue(":montant",     montant);
        query.bindValue(":date",        date.toString("yyyy-MM-dd")); // string → TO_DATE()
        query.bindValue(":statut",      statut);
        query.bindValue(":description", description);
        query.bindValue(":id_emp",      id_emp);
        query.bindValue(":id_prod",     id_prod);
        query.bindValue(":id_bat",      id_bat);

        if (!query.exec()) {
            QMessageBox::critical(this, "Erreur DB",
                                  "Erreur lors de l'ajout:\n" + query.lastError().text());
            return;
        }
        QMessageBox::information(this, "Succès", "Transaction ajoutée avec succès !");

    } else {
        if (m_currentEditingId < 0) return;

        QSqlQuery query;
        query.prepare(
            "UPDATE TRANSACTIONS SET "
            "  TITRE       = :titre, "
            "  TYPE_TRANS  = :type, "
            "  SOUS_TYPE   = :sous_type, "
            "  MONTANT     = :montant, "
            "  DATE_TRANS  = TO_DATE(:date,'YYYY-MM-DD'), "
            "  STATUT      = :statut, "
            "  DESCRIPTION = :description, "
            "  ID_EMP      = :id_emp, "
            "  ID_PROD     = :id_prod, "
            "  ID_BAT      = :id_bat "
            "WHERE ID_TRANS = :id"
            );
        query.bindValue(":titre",       titre);
        query.bindValue(":type",        type_trans);
        query.bindValue(":sous_type",   sous_type);
        query.bindValue(":montant",     montant);
        query.bindValue(":date",        date.toString("yyyy-MM-dd")); // string → TO_DATE()
        query.bindValue(":statut",      statut);
        query.bindValue(":description", description);
        query.bindValue(":id_emp",      id_emp);
        query.bindValue(":id_prod",     id_prod);
        query.bindValue(":id_bat",      id_bat);
        query.bindValue(":id",          m_currentEditingId);

        if (!query.exec()) {
            QMessageBox::critical(this, "Erreur DB",
                                  "Erreur lors de la modification:\n" + query.lastError().text());
            return;
        }
        QMessageBox::information(this, "Succès", "Transaction modifiée avec succès !");
    }

    loadTransactions();
    switchToAddMode();
}

// ============================================================
//  SUPPRIMER — DELETE
// ============================================================
void finances::onSupprimerClicked()
{
    if (m_currentEditingId < 0) return;

    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation",
        QString("Supprimer la transaction #%1 ?").arg(m_currentEditingId),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        QSqlQuery query;
        query.prepare("DELETE FROM TRANSACTIONS WHERE ID_TRANS = :id");
        query.bindValue(":id", m_currentEditingId);

        if (!query.exec()) {
            QMessageBox::critical(this, "Erreur DB",
                                  "Erreur lors de la suppression:\n" + query.lastError().text());
            return;
        }
        QMessageBox::information(this, "Supprimé", "Transaction supprimée avec succès.");
        loadTransactions();
        switchToAddMode();
    }
}

// ============================================================
//  ANNULER
// ============================================================
void finances::onAnnulerClicked()
{
    switchToAddMode();
}

// ============================================================
//  SOUS TYPE CHANGED
//  Populates m_comboIdEntite based on selected sous-type
// ============================================================
void finances::onSousTypeChanged(const QString &sousType)
{
    if (!m_comboIdEntite) return;

    m_comboIdEntite->clear();
    m_comboIdEntite->setEnabled(true);

    QSqlQuery query;
    if (sousType == "Salaire") {
        query.prepare("SELECT ID_EMP FROM EMPLOYEES");
    } else if (sousType == "Frigou") {
        query.prepare("SELECT ID_PROD FROM PRODUITS");
    } else if (sousType == "Quai") {
        query.prepare("SELECT ID_BAT FROM BATEAUX");
    } else {
        // "Autre" — no linked entity
        m_comboIdEntite->setEnabled(false);
        return;
    }

    if (query.exec()) {
        while (query.next()) {
            QString idStr = query.value(0).toString();
            m_comboIdEntite->addItem(idStr, query.value(0).toInt());
        }
    } else {
        qDebug() << "Erreur de chargement des IDs:" << query.lastError().text();
    }
}

// ============================================================
//  ARCHIVER
//  1. Check server reachable (offline guard)
//  2. SELECT all IS_ARCHIVED = 0 transactions
//  3. Serialize to pipe-delimited lines
//  4. Send batch via ArchiveClient (one socket session)
//  5. On ACK → UPDATE IS_ARCHIVED = 1 (only after confirmed write)
// ============================================================
void finances::onArchiverClicked()
{
    ArchiveClient client(this);

    // Offline check — fast 1s probe before attempting full batch
    if (!client.isServerReachable()) {
        QMessageBox::warning(this, "Serveur Indisponible",
                             "Le serveur d'archivage est inaccessible.\n"
                             "Les transactions non archivées seront envoyées\n"
                             "lors de la prochaine connexion.");
        return;
    }

    // Fetch all pending (not yet archived) transactions
    QSqlQuery query;
    query.prepare(
        "SELECT ID_TRANS, TITRE, MONTANT, DATE_TRANS, SOUS_TYPE, "
        "       NVL(ID_EMP, NVL(ID_PROD, ID_BAT)) "
        "FROM TRANSACTIONS "
        "WHERE IS_ARCHIVED = 0 "
        "ORDER BY DATE_TRANS ASC"
        );

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur DB",
                              "Erreur lors de la récupération:\n" + query.lastError().text());
        return;
    }

    QStringList rows;
    QList<int>  pendingIds;

    while (query.next()) {
        int     id       = query.value(0).toInt();
        QString titre    = query.value(1).toString();
        double  montant  = query.value(2).toDouble();
        QString date     = query.value(3).toDate().toString("yyyy-MM-dd");
        QString sousType = query.value(4).toString();
        QString idEntite = query.value(5).isNull() ? "NULL" : query.value(5).toString();

        // Format: ID|TITRE|MONTANT|DATE|SOUS_TYPE|ID_ENTITE
        rows << QString("%1|%2|%3|%4|%5|%6")
                    .arg(id).arg(titre)
                    .arg(QString::number(montant, 'f', 3))
                    .arg(date).arg(sousType).arg(idEntite);
        pendingIds << id;
    }

    if (rows.isEmpty()) {
        QMessageBox::information(this, "Archivage",
                                 "Toutes les transactions sont déjà archivées. ✅");
        return;
    }

    // Send batch — one socket session for all rows
    bool ackReceived = client.sendBatch(rows);

    if (!ackReceived) {
        QMessageBox::critical(this, "Échec d'archivage",
                              "Le serveur n'a pas confirmé l'écriture sur disque.\n"
                              "Les transactions restent en attente.");
        return;
    }

    // Mark as archived ONLY after server confirmed with ACK
    QSqlQuery updateQuery;
    updateQuery.prepare(
        "UPDATE TRANSACTIONS SET IS_ARCHIVED = 1 WHERE ID_TRANS = :id"
        );
    int successCount = 0;
    for (int id : pendingIds) {
        updateQuery.bindValue(":id", id);
        if (updateQuery.exec()) successCount++;
    }

    QMessageBox::information(this, "Archivage Réussi",
                             QString("✅ %1 transaction(s) archivée(s) avec succès.").arg(successCount));

    loadTransactions(); // refresh — archived rows now appear grey
}

// ============================================================
//  EXPORTER EXCEL
//  Writes current table data to a CSV file (opens in Excel)
// ============================================================
void finances::onExporterExcelClicked()
{
    QString filePath = QFileDialog::getSaveFileName(
        this,
        "Exporter vers Excel",
        "transactions_export.csv",
        "Fichiers CSV (*.csv);;Tous les fichiers (*)"
        );

    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier:\n" + filePath);
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    // Write BOM for Excel UTF-8 compatibility
    out << "\xEF\xBB\xBF";

    // Headers — skip the raw ID column (col 0), include all visible columns
    out << "ID;Titre;Date;Montant (TND);Type;Sous Type;Statut;Description;Entité\n";

    QTableWidget* table = m_tableTransactions;
    if (!table) return;
    for (int row = 0; row < table->rowCount(); ++row) {
        QStringList rowData;
        for (int col = 0; col < table->columnCount(); ++col) {
            QTableWidgetItem* item = table->item(row, col);
            QString cellText = item ? item->text() : "";
            // Remove TND suffix for clean numeric data in Excel
            if (col == 3) cellText.remove(" TND");
            // Escape semicolons inside cell content
            cellText.replace(";", ",");
            rowData << cellText;
        }
        out << rowData.join(";") << "\n";
    }

    file.close();
    QMessageBox::information(this, "Export réussi",
                             QString("Données exportées avec succès :\n%1\n\n%2 transaction(s) exportée(s).")
                                 .arg(filePath)
                                 .arg(table->rowCount()));
}

// ============================================================
//  STATISTIQUES POPUP
//  Modal dialog showing breakdown by type and sous-type
// ============================================================
void finances::onStatistiquesClicked()
{
    QDialog* dlg = new QDialog(this);
    dlg->setWindowTitle("📊 Statistiques Financières");
    dlg->setMinimumSize(480, 520);
    dlg->setAttribute(Qt::WA_DeleteOnClose);

    QVBoxLayout* mainLayout = new QVBoxLayout(dlg);
    mainLayout->setSpacing(14);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // ── Title ────────────────────────────────────────────────
    QLabel* title = new QLabel("📊 Tableau de Bord Financier");
    title->setAlignment(Qt::AlignCenter);
    QFont titleFont = title->font();
    titleFont.setPointSize(13);
    titleFont.setBold(true);
    title->setFont(titleFont);
    mainLayout->addWidget(title);

    // ── Fetch global totals ──────────────────────────────────
    QSqlQuery q;
    double totalRecettes = 0, totalDepenses = 0;
    int totalCount = 0;

    q.exec("SELECT COUNT(*) FROM TRANSACTIONS");
    if (q.next()) totalCount = q.value(0).toInt();

    q.exec("SELECT NVL(SUM(MONTANT),0) FROM TRANSACTIONS WHERE TYPE_TRANS='Recette'");
    if (q.next()) totalRecettes = q.value(0).toDouble();

    q.exec("SELECT NVL(SUM(MONTANT),0) FROM TRANSACTIONS WHERE TYPE_TRANS='Depense'");
    if (q.next()) totalDepenses = q.value(0).toDouble();

    double balance = totalRecettes - totalDepenses;
    double total   = totalRecettes + totalDepenses;

    // ── Summary cards row ────────────────────────────────────
    QHBoxLayout* cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(10);

    auto makeCard = [](const QString& emoji, const QString& label,
                       const QString& value, const QString& color) -> QFrame* {
        QFrame* card = new QFrame();
        card->setFrameShape(QFrame::StyledPanel);
        card->setStyleSheet(QString(
                                "QFrame { background: %1; border-radius: 8px; padding: 4px; }").arg(color));
        QVBoxLayout* cl = new QVBoxLayout(card);
        cl->setSpacing(2);
        QLabel* lEmoji = new QLabel(emoji);
        lEmoji->setAlignment(Qt::AlignCenter);
        QLabel* lVal = new QLabel(value);
        lVal->setAlignment(Qt::AlignCenter);
        QFont f = lVal->font(); f.setBold(true); f.setPointSize(11); lVal->setFont(f);
        QLabel* lLbl = new QLabel(label);
        lLbl->setAlignment(Qt::AlignCenter);
        cl->addWidget(lEmoji);
        cl->addWidget(lVal);
        cl->addWidget(lLbl);
        return card;
    };

    cardsLayout->addWidget(makeCard("📋", "Transactions", QString::number(totalCount), "#E3F2FD"));
    cardsLayout->addWidget(makeCard("📈", "Recettes",
                                    QString::number(totalRecettes, 'f', 2) + " TND", "#E8F5E9"));
    cardsLayout->addWidget(makeCard("📉", "Dépenses",
                                    QString::number(totalDepenses, 'f', 2) + " TND", "#FFEBEE"));
    cardsLayout->addWidget(makeCard(balance >= 0 ? "✅" : "⚠️", "Solde",
                                    QString::number(balance, 'f', 2) + " TND",
                                    balance >= 0 ? "#F1F8E9" : "#FFF3E0"));
    mainLayout->addLayout(cardsLayout);

    // ── Recettes vs Dépenses bar ──────────────────────────────
    QLabel* sepLabel = new QLabel("Répartition Recettes / Dépenses");
    sepLabel->setAlignment(Qt::AlignCenter);
    QFont sepFont = sepLabel->font(); sepFont.setBold(true); sepLabel->setFont(sepFont);
    mainLayout->addWidget(sepLabel);

    if (total > 0) {
        QHBoxLayout* barRow = new QHBoxLayout();
        QLabel* lRec = new QLabel(QString("📈 %1%").arg(int(totalRecettes / total * 100)));
        lRec->setAlignment(Qt::AlignLeft);
        QProgressBar* bar = new QProgressBar();
        bar->setRange(0, 100);
        bar->setValue(int(totalRecettes / total * 100));
        bar->setTextVisible(false);
        bar->setFixedHeight(18);
        bar->setStyleSheet(
            "QProgressBar { border-radius:9px; background:#FFCDD2; }"
            "QProgressBar::chunk { border-radius:9px; background:#66BB6A; }");
        QLabel* lDep = new QLabel(QString("📉 %1%").arg(int(totalDepenses / total * 100)));
        lDep->setAlignment(Qt::AlignRight);
        barRow->addWidget(lRec);
        barRow->addWidget(bar, 1);
        barRow->addWidget(lDep);
        mainLayout->addLayout(barRow);
    }

    // ── Breakdown by Sous-Type ───────────────────────────────
    QLabel* subTitle = new QLabel("Détail par Sous-Type");
    subTitle->setAlignment(Qt::AlignCenter);
    QFont subFont = subTitle->font(); subFont.setBold(true); subTitle->setFont(subFont);
    mainLayout->addWidget(subTitle);

    QSqlQuery subQ;
    subQ.exec(
        "SELECT SOUS_TYPE, TYPE_TRANS, NVL(SUM(MONTANT),0), COUNT(*) "
        "FROM TRANSACTIONS "
        "GROUP BY SOUS_TYPE, TYPE_TRANS "
        "ORDER BY SOUS_TYPE, TYPE_TRANS"
        );

    while (subQ.next()) {
        QString sousType  = subQ.value(0).toString();
        QString typeTrans = subQ.value(1).toString();
        double  montant   = subQ.value(2).toDouble();
        int     count     = subQ.value(3).toInt();

        QString emoji = (typeTrans == "Recette") ? "📈" : "📉";
        QString bgCol = (typeTrans == "Recette") ? "#F1F8E9" : "#FFF3E0";

        QFrame* row = new QFrame();
        row->setStyleSheet(QString("QFrame { background:%1; border-radius:6px; }").arg(bgCol));
        QHBoxLayout* rl = new QHBoxLayout(row);
        rl->setContentsMargins(10, 6, 10, 6);

        QLabel* lType = new QLabel(QString("%1 %2 — %3").arg(emoji, sousType, typeTrans));
        QLabel* lInfo = new QLabel(
            QString("%1 tx  |  %2 TND")
                .arg(count)
                .arg(QString::number(montant, 'f', 2)));
        lInfo->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        QFont bf = lInfo->font(); bf.setBold(true); lInfo->setFont(bf);

        rl->addWidget(lType, 1);
        rl->addWidget(lInfo);
        mainLayout->addWidget(row);
    }

    mainLayout->addStretch();

    // ── Close button ─────────────────────────────────────────
    QPushButton* closeBtn = new QPushButton("✖ Fermer");
    closeBtn->setFixedHeight(38);
    connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::accept);
    mainLayout->addWidget(closeBtn);

    dlg->exec();
}
