#include "gpecheurs.h"
#include "statisticsdialog.h"
#include <QDebug>
#include <QPushButton>
#include <QLabel>
#include <QSizePolicy>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMap>
#include <QList>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QFileDialog>
#include <QDir>
#include <QPrinter>
#include <QPainter>
#include <QPageSize>
#include <QPageLayout>
#include <QRegularExpression>
#include <QHeaderView>

#include "arduinoscenariodialog.h"
// ════════════════════════════════════════════════════════════════════════════
//  Helper macro: find a child widget by its _p-suffixed object name.
//  Logs a warning if the widget is not found so bugs are easy to spot.
// ════════════════════════════════════════════════════════════════════════════
#define FIND(Type, varName, objectName)                                    \
varName = m_page->findChild<Type*>(objectName);                        \
    if (!varName)                                                           \
    qWarning() << "GPecheurs: widget not found:" << objectName;

// ════════════════════════════════════════════════════════════════════════════
//  Constructor — receives the already-created page_pecheurs widget
// ════════════════════════════════════════════════════════════════════════════
GPecheurs::GPecheurs(QWidget *page, QObject *parent)
    : QObject(parent)
    , m_page(page)
    , m_mode(PanelMode::ADD)
    , m_currentEditingRow(-1)
    , m_sortClause("ORDER BY nom ASC")
    , m_searchText("")
{
    // ── Resolve all widget pointers (names have _p suffix from the merge) ──
    FIND(QTableWidget, tableWidget_pecheurs,   "tableWidget_pecheurs")
    FIND(QLineEdit,    lineEdit_nom_ajout,      "lineEdit_nom_ajout_p")
    FIND(QLineEdit,    lineEdit_prenom_ajout,   "lineEdit_prenom_ajout_p")
    FIND(QLineEdit,    lineEdit_cin_ajout,      "lineEdit_cin_ajout_p")
    FIND(QLineEdit,    lineEdit_telephone_ajout,"lineEdit_telephone_ajout_p")
    FIND(QLineEdit,    lineEdit_licence_ajout,    "lineEdit_licence_ajout_p")
    FIND(QDateEdit,    dateEdit_expiration_ajout, "dateEdit_expiration_ajout_p")
    FIND(QComboBox,    comboBox_statut_ajout,   "comboBox_statut_ajout_p")
    FIND(QGroupBox,    groupBox_ajout,          "groupBox_ajout_p")
    FIND(QPushButton,  pushButton_ajouter,      "pushButton_ajouter_p")
    FIND(QPushButton,  pushButton_renouveler,   "pushButton_renouveler_p")
    FIND(QPushButton,  pushButton_supprimer,    "pushButton_supprimer_p")
    FIND(QPushButton,  pushButton_modifier,     "pushButton_modifier_p")
    FIND(QPushButton,  pushButton_enroll_face,  "pushButton_enroll_face_p")
    FIND(QLineEdit,    lineEdit_recherche,      "lineEdit_recherche_p")
    FIND(QComboBox,    comboBox_tri,            "comboBox_tri_p")
    FIND(QPushButton,  pushButton_reset_filtres,"pushButton_reset_filtres_p")
    FIND(QPushButton,  pushButton_exporter,     "pushButton_exporter_p")
    FIND(QPushButton,  pushButton_statistiques, "pushButton_statistiques_p")
    FIND(QPushButton,  pushButton_face_auth,          "pushButton_face_auth_p")
    FIND(QPushButton,  pushButton_arduino_scenario,   "pushButton_arduino_scenario_p")
    FIND(QLabel,       label_total_count,             "label_total_count_p")
    FIND(QLabel,       label_actifs_count,      "label_actifs_count_p")
    FIND(QLabel,       label_expire_count,      "label_expire_count_p")
    FIND(QLabel,       label_expired_count,     "label_expired_count_p")
    FIND(QPushButton, pushButton_weather_alert, "pushButton_weather_alert_p")

    // ── Table setup ────────────────────────────────────────────────────────
    if (tableWidget_pecheurs) {
        tableWidget_pecheurs->setSizePolicy(QSizePolicy::Expanding,
                                            QSizePolicy::Expanding);
        tableWidget_pecheurs->horizontalHeader()->setStretchLastSection(true);
        tableWidget_pecheurs->verticalHeader()->setVisible(false);
    }

    // ── Layout stretch on mainContentLayout_p ─────────────────────────────
    if (QHBoxLayout *lay = m_page->findChild<QHBoxLayout*>("mainContentLayout_p")) {
        lay->setStretch(0, 1);
        lay->setStretch(1, 4);
    }

    // ── Stat-card minimum widths (allow them to shrink freely) ─────────────
    const QStringList cardNames = {
        "statCard1_p", "statCard2_p", "statCard3_p", "statCard4_p"
    };
    for (const QString &n : cardNames) {
        if (QWidget *w = m_page->findChild<QWidget*>(n))
            w->setMinimumWidth(0);
    }

    // ── Fullscreen button — operate on the top-level window ───────────────
    if (QPushButton *fsBtn = m_page->findChild<QPushButton*>("pushButton_fullscreen_p")) {
        connect(fsBtn, &QPushButton::clicked, [this]() {
            QWidget *win = m_page->window();
            if (win->isFullScreen()) win->showNormal();
            else                     win->showFullScreen();
        });
    }

    // ── Widget stylesheets ─────────────────────────────────────────────────
    if (lineEdit_recherche)
        lineEdit_recherche->setStyleSheet(
            "QLineEdit {"
            "   background-color:white; border:2px solid #CCCCCC;"
            "   border-radius:8px; padding:12px 15px; font-size:14px; color:#333333; }"
            "QLineEdit:focus { border-color:#3498DB; background-color:#F8F9FA; }");

    if (comboBox_tri)
        comboBox_tri->setStyleSheet(
            "QComboBox {"
            "   background-color:white; border:2px solid #CCCCCC;"
            "   border-radius:8px; padding:10px 15px; font-size:14px;"
            "   color:#333333; min-height:40px; }"
            "QComboBox:hover { border-color:#3498DB; }"
            "QComboBox::drop-down { border:none; }");

    if (pushButton_ajouter)
        pushButton_ajouter->setStyleSheet(
            "QPushButton { background:#27AE60; color:white; border:none;"
            "   border-radius:8px; padding:12px 20px; font-size:15px; font-weight:bold; }"
            "QPushButton:hover  { background:#219653; }"
            "QPushButton:pressed{ background:#1E8449; }");

    if (pushButton_renouveler)
        pushButton_renouveler->setStyleSheet(
            "QPushButton { background:#F39C12; color:white; border:none;"
            "   border-radius:8px; padding:12px 20px; font-size:15px; font-weight:bold; }"
            "QPushButton:hover  { background:#E67E22; }"
            "QPushButton:pressed{ background:#D35400; }");

    if (pushButton_supprimer)
        pushButton_supprimer->setStyleSheet(
            "QPushButton { background:#E74C3C; color:white; border:none;"
            "   border-radius:8px; padding:12px 20px; font-size:15px; font-weight:bold; }"
            "QPushButton:hover  { background:#C0392B; }"
            "QPushButton:pressed{ background:#A93226; }");

    if (pushButton_modifier)
        pushButton_modifier->setStyleSheet(
            "QPushButton { background:#95A5A6; color:white; border:none;"
            "   border-radius:8px; padding:12px 20px; font-size:15px; font-weight:bold; }"
            "QPushButton:hover  { background:#7F8C8D; }"
            "QPushButton:pressed{ background:#707B7C; }");

    if (pushButton_enroll_face)
        pushButton_enroll_face->setStyleSheet(
            "QPushButton { background:#1565C0; color:white; border:none;"
            "   border-radius:8px; padding:12px 20px; font-size:15px; font-weight:bold; }"
            "QPushButton:hover  { background:#1976D2; }"
            "QPushButton:pressed{ background:#0D47A1; }");
    if (pushButton_arduino_scenario)
        pushButton_arduino_scenario->setStyleSheet(
            "QPushButton { background:#4A148C; color:white; border:none;"
            "   border-radius:8px; padding:12px 20px; font-size:15px; font-weight:bold; }"
            "QPushButton:hover  { background:#6A1B9A; }"
            "QPushButton:pressed{ background:#38006b; }");
    if (pushButton_weather_alert)
        connect(pushButton_weather_alert, &QPushButton::clicked,
                this, &GPecheurs::onWeatherAlertClicked);
    if (QGroupBox *gb = m_page->findChild<QGroupBox*>("groupBox_liste_p"))
        gb->setStyleSheet(
            "QGroupBox { background-color:white; border:2px solid #DDDDDD;"
            "   border-radius:10px; margin-top:10px; padding-top:15px; }"
            "QGroupBox::title { color:#2C3E50; font-size:16px; font-weight:bold;"
            "   padding:5px 15px; background-color:#ECF0F1; border-radius:6px;"
            "   margin-left:10px; }");

    // ── Signal / Slot connections ──────────────────────────────────────────
    if (tableWidget_pecheurs)
        connect(tableWidget_pecheurs, &QTableWidget::itemSelectionChanged,
                this, &GPecheurs::onTableSelectionChanged);

    if (pushButton_ajouter)
        connect(pushButton_ajouter,    &QPushButton::clicked,
                this, &GPecheurs::onEnregistrerClicked);
    if (pushButton_renouveler)
        connect(pushButton_renouveler, &QPushButton::clicked,
                this, &GPecheurs::onRenouvelerClicked);
    if (pushButton_supprimer)
        connect(pushButton_supprimer,  &QPushButton::clicked,
                this, &GPecheurs::onSupprimerClicked);
    if (pushButton_modifier)
        connect(pushButton_modifier,   &QPushButton::clicked,
                this, &GPecheurs::onAnnulerClicked);
    if (lineEdit_recherche)
        connect(lineEdit_recherche, &QLineEdit::textChanged,
                this, &GPecheurs::onSearchChanged);
    if (comboBox_tri)
        connect(comboBox_tri, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &GPecheurs::onSortChanged);
    if (pushButton_reset_filtres)
        connect(pushButton_reset_filtres, &QPushButton::clicked,
                this, &GPecheurs::onResetFiltres);
    if (pushButton_exporter)
        connect(pushButton_exporter, &QPushButton::clicked,
                this, &GPecheurs::onExporterClicked);
    if (pushButton_statistiques)
        connect(pushButton_statistiques, &QPushButton::clicked,
                this, &GPecheurs::onStatistiquesClicked);
    if (pushButton_face_auth)
        connect(pushButton_face_auth, &QPushButton::clicked,
                this, &GPecheurs::onFaceAuthClicked);
    if (pushButton_enroll_face)
        connect(pushButton_enroll_face, &QPushButton::clicked,
                this, &GPecheurs::onFaceEnrollClicked);
    if (pushButton_arduino_scenario)
        connect(pushButton_arduino_scenario, &QPushButton::clicked,
                this, &GPecheurs::onArduinoScenarioClicked);

    // ── SMS Service + Countdown Timer ─────────────────────────────────────
    m_sms = new SmsService(this);

    m_countdownTimer = new QTimer(this);
    m_countdownTimer->setInterval(60000);
    connect(m_countdownTimer, &QTimer::timeout,
            this, &GPecheurs::onCountdownTick);
    m_countdownTimer->start();
}

// ════════════════════════════════════════════════════════════════════════════
//  Public slot: refresh from DB (called when employees switches to this page)
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::loadData()
{
    loadPecheursFromDB();
}

// ════════════════════════════════════════════════════════════════════════════
//  Load / refresh table from DB
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::loadPecheursFromDB()
{
    if (!tableWidget_pecheurs) return;
    tableWidget_pecheurs->setRowCount(0);

    QString sql = "SELECT id, nom, prenom, cin, telephone, licence, "
                  "date_expiration, statut FROM pecheurs " + m_sortClause;

    QSqlQuery query;
    if (query.exec(sql)) {
        int row = 0;
        while (query.next()) {
            tableWidget_pecheurs->insertRow(row);

            auto *idItem = new QTableWidgetItem(query.value("id").toString());
            idItem->setTextAlignment(Qt::AlignCenter);
            tableWidget_pecheurs->setItem(row, 0, idItem);

            tableWidget_pecheurs->setItem(row, 1,
                                          new QTableWidgetItem(query.value("nom").toString().toUpper()));
            tableWidget_pecheurs->setItem(row, 2,
                                          new QTableWidgetItem(query.value("prenom").toString()));

            auto *cinItem = new QTableWidgetItem(query.value("cin").toString());
            cinItem->setTextAlignment(Qt::AlignCenter);
            tableWidget_pecheurs->setItem(row, 3, cinItem);

            tableWidget_pecheurs->setItem(row, 4,
                                          new QTableWidgetItem(query.value("telephone").toString()));
            tableWidget_pecheurs->setItem(row, 5,
                                          new QTableWidgetItem(query.value("licence").toString()));

            QDate expDate = query.value("date_expiration").toDate();
            auto *dateItem = new QTableWidgetItem(
                expDate.isValid() ? expDate.toString("dd/MM/yyyy") : "—");
            dateItem->setTextAlignment(Qt::AlignCenter);
            tableWidget_pecheurs->setItem(row, 6, dateItem);

            // État licence (computed + colored)
            QString etatText;
            QColor  etatColor;
            QDate   today = QDate::currentDate();
            if (!expDate.isValid() || expDate < today) {
                etatText  = "Expiree";  etatColor = QColor("#FDEDEC");
            } else if (expDate <= today.addDays(30)) {
                etatText  = "Bientot";  etatColor = QColor("#FEF9E7");
            } else {
                etatText  = "Valide";   etatColor = QColor("#EAFAF1");
            }
            auto *etatItem = new QTableWidgetItem(etatText);
            etatItem->setBackground(etatColor);
            etatItem->setTextAlignment(Qt::AlignCenter);
            tableWidget_pecheurs->setItem(row, 7, etatItem);

            QString statut = query.value("statut").toString();
            auto *statItem = new QTableWidgetItem(statut);
            statItem->setTextAlignment(Qt::AlignCenter);
            if (statut.contains("Actif", Qt::CaseInsensitive))
                statItem->setForeground(QColor("#27AE60"));
            else
                statItem->setForeground(QColor("#E74C3C"));
            tableWidget_pecheurs->setItem(row, 8, statItem);

            row++;
        }
    } else {
        qDebug() << "loadPecheursFromDB error:" << query.lastError().text();
    }

    tableWidget_pecheurs->resizeColumnsToContents();
    tableWidget_pecheurs->horizontalHeader()->setStretchLastSection(true);

    updateStatCards();
    if (!m_searchText.isEmpty()) filterTableRows();
}

// ════════════════════════════════════════════════════════════════════════════
//  Stat cards
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::updateStatCards()
{
    QSqlQuery q;

    q.exec("SELECT COUNT(*) FROM pecheurs");
    if (q.next() && label_total_count)
        label_total_count->setText(q.value(0).toString());

    q.exec("SELECT COUNT(*) FROM pecheurs WHERE UPPER(statut) LIKE '%ACTIF%'");
    if (q.next() && label_actifs_count)
        label_actifs_count->setText(q.value(0).toString());

    q.exec("SELECT COUNT(*) FROM pecheurs "
           "WHERE date_expiration BETWEEN SYSDATE AND SYSDATE + 30");
    if (q.next() && label_expire_count)
        label_expire_count->setText(q.value(0).toString());

    q.exec("SELECT COUNT(*) FROM pecheurs WHERE date_expiration < SYSDATE");
    if (q.next() && label_expired_count)
        label_expired_count->setText(q.value(0).toString());
}

// ════════════════════════════════════════════════════════════════════════════
//  Search — hide rows that don't match
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onSearchChanged(const QString &text)
{
    m_searchText = text.trimmed().toLower();
    filterTableRows();
}

void GPecheurs::filterTableRows()
{
    if (!tableWidget_pecheurs) return;
    for (int row = 0; row < tableWidget_pecheurs->rowCount(); ++row) {
        bool match = m_searchText.isEmpty();
        if (!match) {
            for (int col : {1, 2, 3, 4, 5}) {
                QTableWidgetItem *item = tableWidget_pecheurs->item(row, col);
                if (item && item->text().toLower().contains(m_searchText)) {
                    match = true; break;
                }
            }
        }
        tableWidget_pecheurs->setRowHidden(row, !match);
    }
}

// ════════════════════════════════════════════════════════════════════════════
//  Sort
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onSortChanged(int index)
{
    switch (index) {
    case 0:  m_sortClause = "ORDER BY nom ASC";              break;
    case 1:  m_sortClause = "ORDER BY nom DESC";             break;
    case 2:  m_sortClause = "ORDER BY date_expiration ASC";  break;
    case 3:  m_sortClause = "ORDER BY date_expiration DESC"; break;
    case 4:  m_sortClause = "ORDER BY statut ASC";           break;
    default: m_sortClause = "ORDER BY nom ASC";              break;
    }
    loadPecheursFromDB();
}

// ════════════════════════════════════════════════════════════════════════════
//  Reset filters
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onResetFiltres()
{
    if (lineEdit_recherche) lineEdit_recherche->clear();
    if (comboBox_tri)       comboBox_tri->setCurrentIndex(0);
    // onSortChanged(0) fires automatically via the signal above
}

// ════════════════════════════════════════════════════════════════════════════
//  Export to PDF
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onExporterClicked()
{
    QString path = QFileDialog::getSaveFileName(m_page, "Exporter la liste",
                                                QDir::homePath() + "/pecheurs_" + QDate::currentDate().toString("yyyy-MM-dd") + ".pdf",
                                                "PDF (*.pdf)");
    if (path.isEmpty()) return;

    // ── Gather visible rows ──────────────────────────────────────────────
    QList<QStringList> rows;
    for (int r = 0; r < tableWidget_pecheurs->rowCount(); ++r) {
        if (tableWidget_pecheurs->isRowHidden(r)) continue;
        QStringList row;
        for (int c = 0; c < tableWidget_pecheurs->columnCount(); ++c) {
            QTableWidgetItem *item = tableWidget_pecheurs->item(r, c);
            row << (item ? item->text() : "");
        }
        rows << row;
    }

    if (rows.isEmpty()) {
        QMessageBox::information(m_page, QString("Aucune donnée"), QString("Aucun pêcheur à exporter."));
        return;
    }

    // ── DB totals for header ────────────────────────────────────────────
    int totalPecheurs = 0, actifs = 0, expireBientot = 0, expires = 0;
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM pecheurs"); if (q.next()) totalPecheurs = q.value(0).toInt();
    q.exec("SELECT COUNT(*) FROM pecheurs WHERE UPPER(statut) LIKE '%ACTIF%'"); if (q.next()) actifs = q.value(0).toInt();
    q.exec("SELECT COUNT(*) FROM pecheurs WHERE date_expiration BETWEEN SYSDATE AND SYSDATE + 30"); if (q.next()) expireBientot = q.value(0).toInt();
    q.exec("SELECT COUNT(*) FROM pecheurs WHERE date_expiration < SYSDATE"); if (q.next()) expires = q.value(0).toInt();

    // ── Build HTML ──────────────────────────────────────────────────────
    QString html = R"(
        <!DOCTYPE html>
        <html>
        <head>
        <meta charset="UTF-8">
        <style>
            @page {
                size: A4 landscape;
                margin: 10mm;
            }
            body {
                font-family: 'Segoe UI', Arial, sans-serif;
                font-size: 10pt;
                margin: 0;
                padding: 0;
            }
            h1 {
                color: #1E3A5F;
                font-size: 16pt;
                margin: 0 0 5px 0;
            }
            .subtitle {
                color: #5A7A9A;
                font-size: 9pt;
                margin-bottom: 15px;
                border-bottom: 1px solid #B0C4DE;
                padding-bottom: 5px;
            }
            .stats {
                display: flex;
                justify-content: space-between;
                background: #F0F4F8;
                padding: 8px 12px;
                border-radius: 8px;
                margin-bottom: 15px;
            }
            .stat-card {
                text-align: center;
                min-width: 80px;
            }
            .stat-value {
                font-size: 14pt;
                font-weight: bold;
                color: #1E3A5F;
            }
            .stat-label {
                font-size: 8pt;
                color: #5A7A9A;
                text-transform: uppercase;
            }
            table {
                width: 100%;
                border-collapse: collapse;
                table-layout: fixed;
                margin-top: 8px;
            }
            th, td {
                border: 1px solid #B0C4DE;
                padding: 5px 3px;
                vertical-align: middle;
            }
            th {
                background: #2E5A8F;
                color: white;
                font-weight: bold;
                text-align: center;
                font-size: 9pt;
            }
            td {
                font-size: 9pt;
                word-wrap: break-word;
            }
            th:nth-child(1) { width: 5%; }
            th:nth-child(2) { width: 10%; }
            th:nth-child(3) { width: 10%; }
            th:nth-child(4) { width: 8%; }
            th:nth-child(5) { width: 10%; }
            th:nth-child(6) { width: 12%; }
            th:nth-child(7) { width: 10%; }
            th:nth-child(8) { width: 12%; }
            th:nth-child(9) { width: 8%; }
            .badge {
                display: inline-block;
                padding: 2px 6px;
                border-radius: 12px;
                font-weight: bold;
                font-size: 8pt;
                text-align: center;
            }
            .badge-actif   { background: #D5F5E3; color: #1A7A45; }
            .badge-inactif { background: #FDEDEC; color: #922B21; }
            .badge-valide  { background: #D5F5E3; color: #1A7A45; }
            .badge-bientot { background: #FDEBD0; color: #7D4B0A; }
            .badge-expire  { background: #FDEDEC; color: #922B21; }
            .footer {
                margin-top: 15px;
                font-size: 8pt;
                color: #7F8C8D;
                text-align: center;
                border-top: 1px solid #D0DDE8;
                padding-top: 6px;
            }
        </style>
        </head>
        <body>
        <h1>Port Manager Pro — Liste des Pêcheurs</h1>
        <div class="subtitle">
            Exporté le )" + QDate::currentDate().toString("dd/MM/yyyy") + R"( |
            Total : )" + QString::number(totalPecheurs) + R"( pêcheurs |
            Affichés : )" + QString::number(rows.size()) + R"(
        </div>
        <div class="stats">
            <div class="stat-card"><div class="stat-value">)" + QString::number(totalPecheurs) + R"(</div><div class="stat-label">Total</div></div>
            <div class="stat-card"><div class="stat-value">)" + QString::number(actifs) + R"(</div><div class="stat-label">Actifs</div></div>
            <div class="stat-card"><div class="stat-value">)" + QString::number(expireBientot) + R"(</div><div class="stat-label">Expirent bientôt</div></div>
            <div class="stat-card"><div class="stat-value">)" + QString::number(expires) + R"(</div><div class="stat-label">Expirés</div></div>
        </div>
        <table>
        <thead>
        <tr>
            <th>ID</th><th>Nom</th><th>Prénom</th><th>CIN</th><th>Tél.</th><th>Licence</th><th>Expiration</th><th>État licence</th><th>Statut</th>
        </tr>
        </thead>
        <tbody>
    )";

    for (const QStringList &row : rows) {
        QString id         = row[0];
        QString nom        = row[1];
        QString prenom     = row[2];
        QString cin        = row[3];
        QString tel        = row[4];
        QString licence    = row[5];
        QString expiration = row[6];
        QString etat       = row[7];
        QString statut     = row[8];

        // Assign back — trimmed() returns a new QString, does NOT modify in place
        statut = statut.remove(QRegularExpression("[^\\x00-\\x7F]")).trimmed();
        etat   = etat.remove(QRegularExpression("[^\\x00-\\x7F]")).trimmed();

        QString badgeEtat, badgeStatut;
        if (etat.contains("Valide", Qt::CaseInsensitive))
            badgeEtat = "<span class='badge badge-valide'>Valide</span>";
        else if (etat.contains("Bient", Qt::CaseInsensitive))  // "Bientôt" — ô stripped, match on ASCII prefix
            badgeEtat = "<span class='badge badge-bientot'>Bientôt expirée</span>";
        else
            badgeEtat = "<span class='badge badge-expire'>Expirée</span>";

        if (statut.contains("Actif", Qt::CaseInsensitive))
            badgeStatut = "<span class='badge badge-actif'>Actif</span>";
        else
            badgeStatut = "<span class='badge badge-inactif'>Inactif</span>";

        html += "<tr>"
                "<td style='text-align:center'>" + id         + "</td>"
                       "<td>"                            + nom        + "</td>"
                        "<td>"                            + prenom     + "</td>"
                           "<td style='text-align:center'>"  + cin        + "</td>"
                        "<td style='text-align:center'>"  + tel        + "</td>"
                        "<td style='text-align:center'>"  + licence    + "</td>"
                            "<td style='text-align:center'>"  + expiration + "</td>"
                               "<td style='text-align:center'>"  + badgeEtat  + "</td>"
                              "<td style='text-align:center'>"  + badgeStatut+ "</td>"
                                "</tr>";
    }

    html += R"(
        </tbody>
        </table>
        <div class="footer">
            Port Manager Pro — Document généré automatiquement — Confidentiel
        </div>
        </body>
        </html>
    )";

    // ── Render to PDF ───────────────────────────────────────────────────
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(path);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);
    printer.setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);

    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);

    QMessageBox::information(m_page, QString("Export réussi"),
                             QString("PDF généré avec succès :\n%1").arg(path));
}
// ════════════════════════════════════════════════════════════════════════════
//  Statistics popup
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onStatistiquesClicked()
{
    StatisticsDialog dlg(m_page);
    dlg.exec();
}

// ════════════════════════════════════════════════════════════════════════════
//  Face Auth
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onFaceAuthClicked()
{
   // FaceAuthDialog *dlg = new FaceAuthDialog(m_page);
    //connect(dlg, &FaceAuthDialog::accessGranted,
           // this, &GPecheurs::onFaceGranted);
    //dlg->setAttribute(Qt::WA_DeleteOnClose);
    //dlg->exec();
}

void GPecheurs::onFaceGranted(int fishermanId)
{
    // Record departure time in our in-memory map
    m_countdownMap[fishermanId] = QDateTime::currentDateTime();
    qDebug() << "Countdown started for fisherman ID:" << fishermanId;

    loadPecheursFromDB();
    updateStatCards();
}
// ════════════════════════════════════════════════════════════════════════════
//  Face Enroll
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onFaceEnrollClicked()
{
    if (m_currentEditingRow < 0 || !tableWidget_pecheurs) return;
    //int id = tableWidget_pecheurs->item(m_currentEditingRow, 0)->text().toInt();
    //FaceEnrollDialog dlg(id, m_page);
    //dlg.exec();
}
/////////////////////////////////////////////////////////////arduino
void GPecheurs::onArduinoScenarioClicked()
{
    ArduinoScenarioDialog dlg(m_page);
    dlg.exec();
}
void GPecheurs::onCountdownTick()
{
    if (m_countdownMap.isEmpty()) return;

    QDateTime now = QDateTime::currentDateTime();
    QList<int> toRemove;

    // Fetch telegram_chat_id for all fishermen in our map
    for (auto it = m_countdownMap.begin(); it != m_countdownMap.end(); ++it) {
        int      id            = it.key();
        QDateTime departure    = it.value();
        qint64   elapsedMins   = departure.secsTo(now) / 60;

        // Fetch this fisherman's data
        QSqlQuery q;
        q.prepare("SELECT nom, prenom, telephone, telegram_chat_id, warned_5h30 "
                  "FROM pecheurs WHERE id = :id");
        q.bindValue(":id", id);
        if (!q.exec() || !q.next()) continue;

        QString nom        = q.value("nom").toString();
        QString prenom     = q.value("prenom").toString();
        QString chatId     = q.value("telegram_chat_id").toString().trimmed();
        int     warned     = q.value("warned_5h30").toInt();

        // ── 5h30 warning ──────────────────────────────────────────────
        if (elapsedMins >= 1 && warned == 0) {
            QString msg = QString(
                              "⚠️ ALERTE PORT MANAGER\n\n"
                              "Bonjour %1 %2,\n"
                              "Il vous reste 30 minutes avant la limite de 6 heures en mer.\n"
                              "Veuillez rentrer au port immédiatement.").arg(prenom, nom);

            if (!chatId.isEmpty()) m_sms->sendMessage(chatId, msg);

            // Mark warned in DB
            QSqlQuery upd;
            upd.prepare("UPDATE pecheurs SET warned_5h30 = 1 WHERE id = :id");
            upd.bindValue(":id", id);
            upd.exec();

            qDebug() << "5h30 warning sent to" << prenom << nom;
        }

        // ── 6h00 — force return ───────────────────────────────────────
        if (elapsedMins >= 2) {
            QString msg = QString(
                              "🚨 LIMITE ATTEINTE — PORT MANAGER\n\n"
                              "Bonjour %1 %2,\n"
                              "Vos 6 heures en mer sont écoulées.\n"
                              "Rentrez au port immédiatement.").arg(prenom, nom);

            if (!chatId.isEmpty()) m_sms->sendMessage(chatId, msg);

            // Reset fisherman status in DB
            QSqlQuery upd;
            upd.prepare("UPDATE pecheurs SET statut = 'Inactif', "
                        "departure_time = NULL, warned_5h30 = 0 "
                        "WHERE id = :id");
            upd.bindValue(":id", id);
            upd.exec();

            // Show supervisor alert
            QMessageBox::warning(m_page, "⚠️ Pêcheur en retard",
                                 QString("Le pêcheur %1 %2 (ID: %3) a dépassé ses 6 heures en mer!\n"
                                         "Statut remis à Inactif.").arg(prenom, nom).arg(id));

            toRemove << id;
        }
    }

    // Remove expired fishermen from map + refresh table
    for (int id : toRemove) m_countdownMap.remove(id);
    if (!toRemove.isEmpty()) {
        loadPecheursFromDB();
        updateStatCards();
    }
}

void GPecheurs::highlightError(QLineEdit *field, const QString &msg)
{
    if (!field) return;
    field->setStyleSheet(
        "QLineEdit { border:2px solid #E74C3C; background-color:#FDEDEC;"
        "border-radius:8px; padding:12px 15px; font-size:14px; }");
    field->setToolTip(msg);
    field->setFocus();
}

void GPecheurs::clearHighlights()
{
    QString normal =
        "QLineEdit { background-color:white; border:2px solid #CCCCCC;"
        "border-radius:8px; padding:12px 15px; font-size:14px; color:#333333; }";
    for (QLineEdit *f : {lineEdit_nom_ajout, lineEdit_prenom_ajout,
                         lineEdit_cin_ajout, lineEdit_telephone_ajout,
                         lineEdit_licence_ajout})
        if (f) f->setStyleSheet(normal);
}

bool GPecheurs::validateForm()
{
    clearHighlights();
    bool valid = true;

    // NOM
    QString nom = lineEdit_nom_ajout ? lineEdit_nom_ajout->text().trimmed() : "";
    if (nom.length() < 2) {
        highlightError(lineEdit_nom_ajout, "Nom: minimum 2 caractères.");
        valid = false;
    } else if (!QRegularExpression("^[a-zA-ZÀ-ÿ\\s\\-]+$").match(nom).hasMatch()) {
        highlightError(lineEdit_nom_ajout, "Nom: lettres uniquement.");
        valid = false;
    }

    // PRÉNOM
    QString prenom = lineEdit_prenom_ajout ? lineEdit_prenom_ajout->text().trimmed() : "";
    if (prenom.length() < 2) {
        highlightError(lineEdit_prenom_ajout, "Prénom: minimum 2 caractères.");
        if (valid) valid = false;
    } else if (!QRegularExpression("^[a-zA-ZÀ-ÿ\\s\\-]+$").match(prenom).hasMatch()) {
        highlightError(lineEdit_prenom_ajout, "Prénom: lettres uniquement.");
        if (valid) valid = false;
    }

    // CIN — exactly 8 digits
    QString cin = lineEdit_cin_ajout ? lineEdit_cin_ajout->text().trimmed() : "";
    if (!QRegularExpression("^\\d{8}$").match(cin).hasMatch()) {
        highlightError(lineEdit_cin_ajout, "CIN: exactement 8 chiffres.");
        if (valid) valid = false;
    }

    // TÉLÉPHONE — 8 digits, starts with 2/4/5/7/9
    QString tel = lineEdit_telephone_ajout ? lineEdit_telephone_ajout->text().trimmed() : "";
    if (!QRegularExpression("^[2457-9]\\d{7}$").match(tel).hasMatch()) {
        highlightError(lineEdit_telephone_ajout,
                       "Téléphone: 8 chiffres, commence par 2, 4, 5, 7 ou 9.");
        if (valid) valid = false;
    }

    // LICENCE
    QString licence = lineEdit_licence_ajout ? lineEdit_licence_ajout->text().trimmed() : "";
    if (licence.length() < 3) {
        highlightError(lineEdit_licence_ajout, "Licence: minimum 3 caractères.");
        if (valid) valid = false;
    }

    // DATE EXPIRATION — must be future date in ADD mode
    if (m_mode == PanelMode::ADD && dateEdit_expiration_ajout) {
        if (dateEdit_expiration_ajout->date() <= QDate::currentDate()) {
            QMessageBox::warning(m_page, "Date invalide",
                                 "La date d'expiration doit être dans le futur.");
            if (valid) valid = false;
        }
    }

    return valid;
}
// ════════════════════════════════════════════════════════════════════════════
//  CRUD slots
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::onTableSelectionChanged()
{
    if (!tableWidget_pecheurs) return;
    QList<QTableWidgetItem*> sel = tableWidget_pecheurs->selectedItems();
    if (sel.isEmpty()) {
        switchToAddMode();
    } else {
        int row = tableWidget_pecheurs->currentRow();
        if (row >= 0) switchToEditMode(row);
    }
}
void GPecheurs::onWeatherAlertClicked()
{
    WeatherAlertDialog dlg(m_sms, m_page);
    dlg.exec();
}
void GPecheurs::onEnregistrerClicked()
{
    if (!validateForm()) return;

    QSqlQuery query;
    int newId = -1;

    if (m_mode == PanelMode::ADD) {
        query.prepare(
            "INSERT INTO pecheurs (id, nom, prenom, cin, telephone, licence, "
            "date_expiration, statut) "
            "VALUES (seq_pecheurs.NEXTVAL, :nom, :prenom, :cin, "
            ":telephone, :licence, :date_expiration, :statut)");
    } else {
        if (m_currentEditingRow < 0 || !tableWidget_pecheurs) return;
        int id = tableWidget_pecheurs->item(m_currentEditingRow, 0)->text().toInt();
        query.prepare(
            "UPDATE pecheurs SET nom=:nom, prenom=:prenom, cin=:cin, "
            "telephone=:telephone, licence=:licence, "
            "date_expiration=:date_expiration, statut=:statut WHERE id=:id");
        query.bindValue(":id", id);
    }

    query.bindValue(":nom",             lineEdit_nom_ajout->text());
    query.bindValue(":prenom",          lineEdit_prenom_ajout->text());
    query.bindValue(":cin",             lineEdit_cin_ajout->text());
    query.bindValue(":telephone",       lineEdit_telephone_ajout ? lineEdit_telephone_ajout->text() : "");
    query.bindValue(":licence",         lineEdit_licence_ajout   ? lineEdit_licence_ajout->text()   : "");
    query.bindValue(":date_expiration", dateEdit_expiration_ajout ? dateEdit_expiration_ajout->date() : QDate::currentDate());
    query.bindValue(":statut",          comboBox_statut_ajout    ? comboBox_statut_ajout->currentText() : "Actif");

    if (!query.exec()) {
        QMessageBox::critical(m_page, "Erreur", "Echec :\n" + query.lastError().text());
        return;
    }

    if (m_mode == PanelMode::ADD) {
        QSqlQuery idQuery("SELECT seq_pecheurs.CURRVAL FROM dual");
        if (idQuery.next()) newId = idQuery.value(0).toInt();

        QMessageBox::information(m_page, "Succes", "Pecheur ajoute !");
        loadPecheursFromDB();

        auto btn = QMessageBox::question(m_page, "Enregistrement biometrique",
                                         "Voulez-vous enregistrer le visage de ce pecheur maintenant ?",
                                         QMessageBox::Yes | QMessageBox::No);
        if (btn == QMessageBox::Yes && newId > 0) {
            //FaceEnrollDialog dlg(newId, m_page);
            //dlg.exec();
        }
    } else {
        QMessageBox::information(m_page, "Succes", "Modifications enregistrees !");
        loadPecheursFromDB();
    }

    switchToAddMode();
}

void GPecheurs::onRenouvelerClicked()
{
    if (m_currentEditingRow < 0 || !dateEdit_expiration_ajout) return;
    dateEdit_expiration_ajout->setDate(QDate::currentDate().addYears(1));
    QMessageBox::information(m_page, "Licence renouvelee",
                             "Date d'expiration mise a jour (+1 an).\n"
                             "Cliquez sur 'Sauvegarder' pour confirmer.");
}

void GPecheurs::onSupprimerClicked()
{
    if (m_currentEditingRow < 0 || !tableWidget_pecheurs) return;
    int id = tableWidget_pecheurs->item(m_currentEditingRow, 0)->text().toInt();

    if (QMessageBox::question(m_page, "Confirmation",
                              "Supprimer definitvement ce pecheur ?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        QSqlQuery query;
        query.prepare("DELETE FROM pecheurs WHERE id = :id");
        query.bindValue(":id", id);
        if (query.exec()) {
            QMessageBox::information(m_page, "Supprime", "Pecheur supprime.");
            loadPecheursFromDB();
        } else {
            QMessageBox::critical(m_page, "Erreur", "Echec :\n" + query.lastError().text());
        }
    }
    switchToAddMode();
}

void GPecheurs::onAnnulerClicked()
{
    switchToAddMode();
}

// ════════════════════════════════════════════════════════════════════════════
//  Mode switches
// ════════════════════════════════════════════════════════════════════════════
void GPecheurs::switchToAddMode()
{
    m_mode = PanelMode::ADD;
    m_currentEditingRow = -1;

    if (lineEdit_nom_ajout)       lineEdit_nom_ajout->clear();
    if (lineEdit_prenom_ajout)    lineEdit_prenom_ajout->clear();
    if (lineEdit_cin_ajout)       lineEdit_cin_ajout->clear();
    if (lineEdit_telephone_ajout) lineEdit_telephone_ajout->clear();
    if (lineEdit_licence_ajout)   lineEdit_licence_ajout->clear();
    if (dateEdit_expiration_ajout)dateEdit_expiration_ajout->setDate(QDate::currentDate());
    if (comboBox_statut_ajout)    comboBox_statut_ajout->setCurrentIndex(0);

    if (groupBox_ajout) groupBox_ajout->setTitle("Ajouter un Nouveau Pecheur");
    if (pushButton_ajouter) pushButton_ajouter->setText("Enregistrer le Pecheur");

    if (pushButton_renouveler)  pushButton_renouveler->setVisible(false);
    if (pushButton_supprimer)   pushButton_supprimer->setVisible(false);
    if (pushButton_modifier)    pushButton_modifier->setVisible(false);
    if (pushButton_enroll_face) pushButton_enroll_face->setVisible(false);

    if (tableWidget_pecheurs) tableWidget_pecheurs->clearSelection();
    updatePanelStyle();
}

void GPecheurs::switchToEditMode(int row)
{
    if (!tableWidget_pecheurs) return;
    if (row < 0 || row >= tableWidget_pecheurs->rowCount()) return;

    m_mode = PanelMode::EDIT;
    m_currentEditingRow = row;

    auto getCol = [&](int col) -> QString {
        QTableWidgetItem *it = tableWidget_pecheurs->item(row, col);
        return it ? it->text() : "";
    };

    if (lineEdit_nom_ajout)       lineEdit_nom_ajout->setText(getCol(1));
    if (lineEdit_prenom_ajout)    lineEdit_prenom_ajout->setText(getCol(2));
    if (lineEdit_cin_ajout)       lineEdit_cin_ajout->setText(getCol(3));
    if (lineEdit_telephone_ajout) lineEdit_telephone_ajout->setText(getCol(4));
    if (lineEdit_licence_ajout)   lineEdit_licence_ajout->setText(getCol(5));

    if (dateEdit_expiration_ajout) {
        QString dateStr = getCol(6);
        QDate date = QDate::fromString(dateStr, "dd/MM/yyyy");
        if (!date.isValid()) date = QDate::fromString(dateStr, "yyyy-MM-dd");
        if (date.isValid()) dateEdit_expiration_ajout->setDate(date);
    }

    if (comboBox_statut_ajout) {
        QString statut = getCol(8);
        comboBox_statut_ajout->setCurrentIndex(
            statut.contains("Actif", Qt::CaseInsensitive) ? 0 : 1);
    }


    if (groupBox_ajout)     groupBox_ajout->setTitle("Modifier le Pecheur");
    if (pushButton_ajouter) pushButton_ajouter->setText("Sauvegarder Modifications");

    if (pushButton_renouveler)  pushButton_renouveler->setVisible(true);
    if (pushButton_supprimer)   pushButton_supprimer->setVisible(true);
    if (pushButton_modifier)    pushButton_modifier->setVisible(true);
    if (pushButton_modifier)    pushButton_modifier->setText("Annuler");
    if (pushButton_enroll_face) pushButton_enroll_face->setVisible(true);

    updatePanelStyle();
}

void GPecheurs::updatePanelStyle()
{
    if (!groupBox_ajout) return;
    QString base =
        "QGroupBox { background-color:white; border-radius:10px; margin-top:15px;"
        "   font-weight:600; color:#1E5A8E; }"
        "QGroupBox::title { subcontrol-origin:margin; subcontrol-position:top left;"
        "   left:15px; padding:4px 12px;"
        "   background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #2E8BC0,stop:1 #1E5A8E);"
        "   color:white; border-radius:6px; font-size:14px; font-weight:bold; }";

    groupBox_ajout->setStyleSheet(
        base + (m_mode == PanelMode::ADD
                    ? "QGroupBox { border:2px solid #27AE60; }"
                    : "QGroupBox { border:2px solid #E67E22; }"));
}
