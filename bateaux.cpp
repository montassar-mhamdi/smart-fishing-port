#include "bateaux.h"
#include "connexion.h"
#include <algorithm>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>
#include <QDateTime>
#include <QSqlQuery>
#include <QSqlError>
#include <QTimer>
#include <QDoubleSpinBox>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QFileDialog>
#include <QDir>
#include <QTextStream>
#include <QTextDocument>
#include <QPrinter>
#include <QPageSize>
#include <QMarginsF>
#include <QTime>
#include <QFont>
#include <QEasingCurve>
#include <QDebug>
#include <QDialog>
#include <QVBoxLayout>

// QtCharts
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QLineSeries>
#include <QtCharts/QCategoryAxis>
#include <QMovie>
#include <QSize>
#include <QProgressBar>
#include <QFrame>
#include <QPixmap>
#include <QPropertyAnimation>
#include <QAbstractAnimation>
#include <QEasingCurve>
#include <QPoint>
#include <QProcess>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QCoreApplication>
#include <QJsonParseError>
#include <QCheckBox>
#include <QListWidgetItem>
#include <QSizePolicy>
#include <QtMath>
#include <QCheckBox>
#include <QListWidgetItem>
#include <QSizePolicy>
// ═══════════════════════════════════════════════════════════════════════
//  CONSTRUCTOR
//  page  = ui->page_bateaux (owned by employees' UI)
// ═══════════════════════════════════════════════════════════════════════
bateaux::bateaux(QWidget *page, QObject *parent)
    : QObject(parent)
    , m_page(page)

{
    // ── Find all child widgets by their merged-UI object names ─────────
    m_groupBoxAjout        = findW<QGroupBox>    ("groupBox_ajout_b");
    m_lineEditNom          = findW<QLineEdit>    ("lineEdit_nom_ajout");
    m_comboType            = findW<QComboBox>    ("comboBox_type_ajout");
    m_lineEditCapacite     = findW<QLineEdit>    ("lineEdit_capacite_ajout");
    m_dateEditAcquisition  = findW<QDateTimeEdit>("dateEdit_acquisition_ajout");
    m_lineEditPoids = m_page->findChild<QLineEdit*>("lineEdit_poids_ajout", Qt::FindChildrenRecursively);
    m_spinTemperature = m_page->findChild<QDoubleSpinBox*>("doubleSpinBox_temperature_moteur", Qt::FindChildrenRecursively);
    m_spinPression = m_page->findChild<QDoubleSpinBox*>("doubleSpinBox_pression_huile", Qt::FindChildrenRecursively);

    m_dateEditAcquisition = findW<QDateTimeEdit>("dateEdit_acquisition_ajout");
    m_comboStatut          = findW<QComboBox>    ("comboBox_statut_ajout_b");
    m_btnAjouter           = findW<QPushButton>  ("pushButton_ajouter_b");
    m_btnSupprimer         = findW<QPushButton>  ("pushButton_supprimer_b");
    m_btnAnnuler           = findW<QPushButton>  ("pushButton_annuler_b");

    m_groupBoxListe        = findW<QGroupBox>    ("groupBox_liste_b");
    m_tableWidget          = findW<QTableWidget> ("tableWidget_bateaux");
    m_lineEditRecherche    = findW<QLineEdit>    ("lineEdit_recherche_b");
    m_comboTri             = findW<QComboBox>    ("comboBox_tri_b");
    m_btnResetFiltres      = findW<QPushButton>  ("pushButton_reset_filtres_b");

    m_labelTotalCount      = findW<QLabel>       ("label_total_count_b");
    m_labelActifsCount     = findW<QLabel>       ("label_actifs_count_b");
    m_labelEnMerCount      = findW<QLabel>       ("label_enmer_count");
    m_labelMaintenanceCount= findW<QLabel>       ("label_maintenance_count");

    m_btnExporter          = findW<QPushButton>  ("pushButton_exporter_b");
    m_btnStatistiques      = findW<QPushButton>  ("pushButton_statistiques_b");
    m_labelDateInfo        = findW<QLabel>       ("label_date_info_b");

    m_stackedWidgetMetiers = findW<QStackedWidget>("stackedWidgetMetiers");

    m_labelChecklistTitre  = findW<QLabel>       ("labelChecklistTitre");
    m_listWidgetChecklist  = findW<QListWidget>  ("listWidgetChecklist");
    m_btnChecklistToutCocher=findW<QPushButton>  ("btnChecklistToutCocher");
    m_btnChecklistRetour   = findW<QPushButton>  ("btnChecklistRetour");

    m_labelPredictionTitre = findW<QLabel>       ("labelPredictionTitre");
    m_progressBarRisque    = findW<QProgressBar> ("progressBarRisque");
    m_graphicsViewPrediction=findW<QGraphicsView>("graphicsViewPrediction");
    m_textEditFacteurs     = findW<QTextEdit>    ("textEditFacteurs");
    m_btnPredictionRetour  = findW<QPushButton>  ("btnPredictionRetour");

    m_statusBar = m_page->window()->findChild<QStatusBar*>("statusbar");

    if (m_statusBar) {
        m_statusBar->hide(); // caché au début
    }

    // ── Initial widget setup ───────────────────────────────────────────
    if (m_tableWidget) {
        m_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_tableWidget->verticalHeader()->setVisible(false);
        m_tableWidget->verticalHeader()->setDefaultSectionSize(70);
        m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    }

    if (m_dateEditAcquisition)
        m_dateEditAcquisition->setDate(QDate::currentDate());

    // ── Date label ────────────────────────────────────────────────────
    if (m_labelDateInfo) {
        QDateTime now = QDateTime::currentDateTime();
        const QStringList jours = {"Lundi","Mardi","Mercredi","Jeudi","Vendredi","Samedi","Dimanche"};
        const QStringList mois  = {"Janvier","Février","Mars","Avril","Mai","Juin",
                                  "Juillet","Août","Septembre","Octobre","Novembre","Décembre"};
        m_labelDateInfo->setText(QString("📅 %1 %2 %3 %4")
                                     .arg(jours[now.date().dayOfWeek()-1])
                                     .arg(now.date().day())
                                     .arg(mois[now.date().month()-1])
                                     .arg(now.date().year()));
    }
    // 🆕 Connexion Arduino
    m_arduino = new Arduino(this);
    m_arduino->connectArduino();

    // 🆕 Le champ poids devient cliquable
    if (m_lineEditPoids) {
        m_lineEditPoids->installEventFilter(this);
        m_lineEditPoids->setCursor(Qt::PointingHandCursor);
        m_lineEditPoids->setReadOnly(true);
    }
    setupConnections();
    loadToTable();
    switchToAddMode();
}
bool bateaux::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_lineEditPoids && event->type() == QEvent::MouseButtonPress) {
        onMesurerPoidsClicked();
        return true;
    }

    return QObject::eventFilter(obj, event);
}
void bateaux::afficherStatusChecklist()
{
    if (!m_statusBar)
        m_statusBar = m_page->window()->findChild<QStatusBar*>("statusbar");

    if (!m_statusBar)
        return;

    m_statusBar->show();
    verifierChecklistIncomplete();
}

// ═══════════════════════════════════════════════════════════════════════
//  CONNECTIONS  (internal bateaux-page only; cross-page nav is wired
//  in employees::setupConnections so it has access to the stacked widget)
// ═══════════════════════════════════════════════════════════════════════
void bateaux::setupConnections()
{
    // Form buttons
    if (m_btnAjouter)   connect(m_btnAjouter,   &QPushButton::clicked, this, &bateaux::onAjouterClicked);
    if (m_btnSupprimer) connect(m_btnSupprimer, &QPushButton::clicked, this, &bateaux::onSupprimerClicked);
    if (m_btnAnnuler)   connect(m_btnAnnuler,   &QPushButton::clicked, this, &bateaux::onAnnulerClicked);

    // Prediction back button
    if (m_btnPredictionRetour)
        connect(m_btnPredictionRetour, &QPushButton::clicked, this, &bateaux::retourAuTableau);

    // Table selection
    if (m_tableWidget)
        connect(m_tableWidget, &QTableWidget::itemSelectionChanged,
                this, &bateaux::onRowSelected);

    // Search / sort
    if (m_lineEditRecherche)
        connect(m_lineEditRecherche, &QLineEdit::textChanged,
                this, &bateaux::onRechercheChanged);
    if (m_comboTri)
        connect(m_comboTri, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &bateaux::onTriChanged);
    if (m_btnResetFiltres)
        connect(m_btnResetFiltres, &QPushButton::clicked, this, &bateaux::onResetFiltres);

    // Export / statistics
    if (m_btnExporter)     connect(m_btnExporter,     &QPushButton::clicked, this, &bateaux::onExporterClicked);
    if (m_btnStatistiques) connect(m_btnStatistiques, &QPushButton::clicked, this, &bateaux::onStatistiquesClicked);

    // Statut change → maintenance prompt
    if (m_comboStatut)
        connect(m_comboStatut, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &bateaux::onStatutChanged);
}

// ═══════════════════════════════════════════════════════════════════════
//  MODE SWITCHING
// ═══════════════════════════════════════════════════════════════════════
void bateaux::switchToAddMode()
{
    currentBateauId = -1;
    clearForm();

    if (m_groupBoxAjout) {
        m_groupBoxAjout->setTitle("➕ Ajouter un Nouveau Bateau");
        m_groupBoxAjout->setStyleSheet("QGroupBox { border-left: 3px solid #27a860; }");
    }

    if (m_btnAjouter)   { m_btnAjouter->setVisible(true);  m_btnAjouter->setText("✅ Enregistrer le Bateau"); }
    if (m_btnSupprimer)   m_btnSupprimer->setVisible(false);
    if (m_btnAnnuler)     m_btnAnnuler->setVisible(false);

    if (m_tableWidget)    m_tableWidget->clearSelection();
}

void bateaux::switchToEditMode()
{
    if (m_groupBoxAjout) {
        m_groupBoxAjout->setTitle("✏️ Modifier le Bateau");
        m_groupBoxAjout->setStyleSheet("QGroupBox { border-left: 3px solid #9b7535; }");
    }

    if (m_btnAjouter)   { m_btnAjouter->setVisible(true);  m_btnAjouter->setText("💾 Sauvegarder Modifications"); }
    if (m_btnSupprimer)   m_btnSupprimer->setVisible(true);
    if (m_btnAnnuler)     m_btnAnnuler->setVisible(true);
}

// ═══════════════════════════════════════════════════════════════════════
//  FORM ACTIONS
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onAjouterClicked()
{
    if (!m_lineEditNom || m_lineEditNom->text().trimmed().isEmpty()) {
        QMessageBox::warning(m_page, "Champ requis", "Le nom du bateau est obligatoire.");
        return;
    }

    double capacite = m_lineEditCapacite ? m_lineEditCapacite->text().trimmed().toDouble() : 0.0;
    double poids = m_lineEditPoids ? m_lineEditPoids->text().trimmed().toDouble() : 0.0;
    double temp = m_spinTemperature ? m_spinTemperature->value() : 0.0;
    double pression = m_spinPression ? m_spinPression->value() : 0.0;

    // 🔵 CAS AJOUT
    if (currentBateauId == -1) {

        QSqlQuery query;
        query.prepare(
            "INSERT INTO bateaux ("
            "id, nom, type, capacite, poids, dateAcquisition, statut, "
            "temperature_moteur, pression_huile, nb_maintenances"
            ") VALUES ("
            "bateaux_seq.NEXTVAL, :nom, :type, :capacite, :poids, "
            "TO_DATE(:date, 'YYYY-MM-DD'), :statut, :temp, :pression, 0)"
            );

        query.bindValue(":nom", m_lineEditNom->text().trimmed());
        query.bindValue(":type", m_comboType ? m_comboType->currentText() : "");
        query.bindValue(":capacite", capacite);
        query.bindValue(":poids", poids);
        query.bindValue(":date", m_dateEditAcquisition ?
                                     m_dateEditAcquisition->date().toString("yyyy-MM-dd") :
                                     QDate::currentDate().toString("yyyy-MM-dd"));
        query.bindValue(":statut", m_comboStatut ? m_comboStatut->currentText() : "");
        query.bindValue(":temp", temp);
        query.bindValue(":pression", pression);

        if (!query.exec()) {
            QMessageBox::critical(m_page, "Erreur",
                                  "Erreur lors de l'ajout:\n" + query.lastError().text());
            return;
        }

        // 🆕 initialiser checklist (si tu l’utilises encore côté DB)


        // 🆕 reset Arduino
        if (m_arduino && m_arduino->isConnected())
            m_arduino->sendCommand("S\n");

        loadToTable();
        switchToAddMode();

        QMessageBox::information(m_page, "Succès", "✅ Bateau ajouté avec succès !");
    }

    // 🟡 CAS MODIFICATION
    else {

        QSqlQuery query;
        query.prepare(
            "UPDATE bateaux SET "
            "nom=:nom, type=:type, capacite=:capacite, poids=:poids, "
            "dateAcquisition=TO_DATE(:date,'YYYY-MM-DD'), statut=:statut, "
            "temperature_moteur=:temp, pression_huile=:pression "
            "WHERE id=:id"
            );

        query.bindValue(":nom", m_lineEditNom->text().trimmed());
        query.bindValue(":type", m_comboType ? m_comboType->currentText() : "");
        query.bindValue(":capacite", capacite);
        query.bindValue(":poids", poids);
        query.bindValue(":date", m_dateEditAcquisition ?
                                     m_dateEditAcquisition->date().toString("yyyy-MM-dd") :
                                     QDate::currentDate().toString("yyyy-MM-dd"));
        query.bindValue(":statut", m_comboStatut ? m_comboStatut->currentText() : "");
        query.bindValue(":temp", temp);
        query.bindValue(":pression", pression);
        query.bindValue(":id", currentBateauId);

        if (!query.exec()) {
            QMessageBox::critical(m_page, "Erreur",
                                  "Erreur lors de la modification:\n" + query.lastError().text());
            return;
        }

        // 🆕 reset Arduino
        if (m_arduino && m_arduino->isConnected())
            m_arduino->sendCommand("S\n");

        loadToTable();
        switchToAddMode();

        QMessageBox::information(m_page, "Succès", "✅ Modifications enregistrées !");
    }
}
void bateaux::onSupprimerClicked()
{
    if (currentBateauId == -1) return;

    QString nomBateau;
    QSqlQuery nameQ;
    nameQ.prepare("SELECT nom FROM bateaux WHERE id = :id");
    nameQ.bindValue(":id", currentBateauId);
    if (nameQ.exec() && nameQ.next())
        nomBateau = nameQ.value(0).toString();

    if (QMessageBox::question(m_page, "Confirmation",
                              QString("Supprimer définitivement le bateau \"%1\" ?").arg(nomBateau),
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes)
    {
        QSqlQuery query;
        query.prepare("DELETE FROM bateaux WHERE id = :id");
        query.bindValue(":id", currentBateauId);
        if (!query.exec()) {
            QMessageBox::critical(m_page, "Erreur",
                                  "Erreur lors de la suppression:\n" + query.lastError().text());
            return;
        }
        loadToTable();
        switchToAddMode();
        QMessageBox::information(m_page, "Succès", "🗑️ Bateau supprimé.");
    }
}

void bateaux::onAnnulerClicked()
{
    switchToAddMode();
}

// ═══════════════════════════════════════════════════════════════════════
//  ROW SELECTION
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onRowSelected()
{
    if (!m_tableWidget) return;
    if (m_tableWidget->selectedItems().isEmpty()) return;

    int row = m_tableWidget->currentRow();
    if (row < 0) return;

    QTableWidgetItem *idItem = m_tableWidget->item(row, 0);
    if (!idItem) return;
    currentBateauId = idItem->text().toInt();

    populateFormFromRow(row);
    switchToEditMode();
}

void bateaux::populateFormFromRow(int row)
{
    if (!m_tableWidget) return;

    auto cell = [&](int col) -> QString {
        QTableWidgetItem *it = m_tableWidget->item(row, col);
        return it ? it->text() : "";
    };

    if (m_lineEditNom) m_lineEditNom->setText(cell(1));

    if (m_comboType) {
        int idx = m_comboType->findText(cell(2));
        m_comboType->setCurrentIndex(idx >= 0 ? idx : 0);
    }

    if (m_lineEditCapacite) m_lineEditCapacite->setText(cell(3));
    if (m_lineEditPoids) m_lineEditPoids->setText(cell(4));

    if (m_dateEditAcquisition) {
        QDate d = QDate::fromString(cell(5), "dd/MM/yyyy");
        m_dateEditAcquisition->setDate(d.isValid() ? d : QDate::currentDate());
    }

    if (m_comboStatut) {
        int idx = m_comboStatut->findText(cell(6));
        m_comboStatut->setCurrentIndex(idx >= 0 ? idx : 0);
    }

    Bateau b = trouverBateauParId(currentBateauId);

    if (m_spinTemperature)
        m_spinTemperature->setValue(b.temperatureMoteur);

    if (m_spinPression)
        m_spinPression->setValue(b.pressionHuile);
}
// ═══════════════════════════════════════════════════════════════════════
//  TABLE LOADING FROM DATABASE
// ═══════════════════════════════════════════════════════════════════════
void bateaux::loadToTable()
{
    if (!m_tableWidget)
        return;

    m_tableWidget->setRowCount(0);
    bateauxList.clear();

    m_tableWidget->setColumnCount(8);
    m_tableWidget->setHorizontalHeaderLabels(
        QStringList() << "ID"
                      << "Nom"
                      << "Type"
                      << "Capacité (kg)"
                      << "Poids (g)"
                      << "Date Acquisition"
                      << "Statut"
                      << "Actions"
        );

    QSqlQuery query;
    query.prepare(
        "SELECT id, nom, type, capacite, "
        "NVL(poids, 0), "
        "dateAcquisition, "
        "statut, "
        "NVL(temperature_moteur, 0), "
        "NVL(pression_huile, 0), "
        "NVL(nb_maintenances, 0), "
        "date_derniere_maintenance, "
        "NVL(checklist_etat, '{}') "
        "FROM bateaux "
        "ORDER BY id"
        );

    if (!query.exec()) {
        QMessageBox::critical(
            m_page,
            "Erreur",
            "Erreur lors du chargement des bateaux :\n" + query.lastError().text()
            );
        return;
    }

    while (query.next()) {
        Bateau b;
        b.id = query.value(0).toInt();
        b.nom = query.value(1).toString();
        b.type = query.value(2).toString();
        b.capacite = query.value(3).toDouble();
        b.poids = query.value(4).toDouble();
        b.dateAcquisition = query.value(5).toDate();
        b.statut = query.value(6).toString();
        b.temperatureMoteur = query.value(7).toDouble();
        b.pressionHuile = query.value(8).toDouble();
        b.nbMaintenances = query.value(9).toInt();
        b.dateDerniereMaintenance = query.value(10).toDate();
        b.checklistEtat = query.value(11).toString();

        bateauxList.append(b);

        int row = m_tableWidget->rowCount();
        m_tableWidget->insertRow(row);

        m_tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(b.id)));
        m_tableWidget->setItem(row, 1, new QTableWidgetItem(b.nom));
        m_tableWidget->setItem(row, 2, new QTableWidgetItem(b.type));
        m_tableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(b.capacite, 'f', 1)));
        m_tableWidget->setItem(row, 4, new QTableWidgetItem(QString::number(b.poids, 'f', 1)));
        m_tableWidget->setItem(row, 5, new QTableWidgetItem(b.dateAcquisition.toString("dd/MM/yyyy")));
        m_tableWidget->setItem(row, 6, new QTableWidgetItem(b.statut));

        QWidget *cell = new QWidget();
        QHBoxLayout *layout = new QHBoxLayout(cell);
        layout->setContentsMargins(4, 2, 4, 2);
        layout->setSpacing(6);

        QPushButton *btnChecklist = new QPushButton("📋");
        btnChecklist->setFixedSize(28, 28);
        btnChecklist->setStyleSheet(
            "background:#2E8BC0;"
            "color:white;"
            "border-radius:6px;"
            );

        connect(btnChecklist, &QPushButton::clicked, [this, b]() {
            loadToTable(); // recharge les données fraîches depuis Oracle

            Bateau fresh = trouverBateauParId(b.id);
            ouvrirChecklistPourBateau(fresh.id, fresh.nom);
        });

        QPushButton *btnPrediction = new QPushButton("🔮");
        btnPrediction->setFixedSize(28, 28);
        btnPrediction->setStyleSheet(
            "background:#9B59B6;"
            "color:white;"
            "border-radius:6px;"
            );

        connect(btnPrediction, &QPushButton::clicked, [this, b]() {
            loadToTable();

            Bateau fresh = trouverBateauParId(b.id);
            ouvrirPredictionPourBateau(fresh.id, fresh.nom);
        });

        QPushButton *btnModifier = new QPushButton("✏️");
        btnModifier->setFixedSize(28, 28);

        connect(btnModifier, &QPushButton::clicked, [this, b]() {
            currentBateauId = b.id;

            if (m_lineEditNom)
                m_lineEditNom->setText(b.nom);

            if (m_comboType)
                m_comboType->setCurrentText(b.type);

            if (m_lineEditCapacite)
                m_lineEditCapacite->setText(QString::number(b.capacite, 'f', 1));

            if (m_lineEditPoids)
                m_lineEditPoids->setText(QString::number(b.poids, 'f', 1));

            if (m_dateEditAcquisition)
                m_dateEditAcquisition->setDate(b.dateAcquisition);

            if (m_comboStatut)
                m_comboStatut->setCurrentText(b.statut);

            if (m_spinTemperature)
                m_spinTemperature->setValue(b.temperatureMoteur);

            if (m_spinPression)
                m_spinPression->setValue(b.pressionHuile);

            switchToEditMode();
        });

        QPushButton *btnSupprimer = new QPushButton("🗑️");
        btnSupprimer->setFixedSize(28, 28);

        connect(btnSupprimer, &QPushButton::clicked, [this, b]() {
            QMessageBox::StandardButton reply = QMessageBox::question(
                m_page,
                "Confirmation",
                QString("Supprimer définitivement le bateau \"%1\" ?").arg(b.nom),
                QMessageBox::Yes | QMessageBox::No
                );

            if (reply == QMessageBox::Yes) {
                QSqlQuery q;
                q.prepare("DELETE FROM bateaux WHERE id = :id");
                q.bindValue(":id", b.id);

                if (!q.exec()) {
                    QMessageBox::critical(
                        m_page,
                        "Erreur",
                        "Erreur lors de la suppression :\n" + q.lastError().text()
                        );
                    return;
                }

                loadToTable();
                switchToAddMode();
                verifierChecklistIncomplete();
                QMessageBox::information(m_page, "Succès", "🗑️ Bateau supprimé.");
            }
        });

        layout->addWidget(btnChecklist);
        layout->addWidget(btnPrediction);
        layout->addWidget(btnModifier);
        layout->addWidget(btnSupprimer);

        m_tableWidget->setCellWidget(row, 7, cell);
        m_tableWidget->setColumnWidth(7, 200);
    }

    updateStats();
}Bateau bateaux::trouverBateauParId(int bateauId) const
{
    for (const Bateau &b : bateauxList) {
        if (b.id == bateauId)
            return b;
    }

    return Bateau{};
}// ═══════════════════════════════════════════════════════════════════════
//  SHOW / HIDE INNER STACKED WIDGET
// ═══════════════════════════════════════════════════════════════════════
void bateaux::echangerGroupBoxEtStackedWidget(bool afficherStackedWidget)
{
    if (afficherStackedWidget) {
        if (m_groupBoxAjout)
            m_groupBoxAjout->hide();

        if (m_groupBoxListe)
            m_groupBoxListe->hide();

        if (m_stackedWidgetMetiers) {
            m_stackedWidgetMetiers->show();
            m_stackedWidgetMetiers->raise();
        }
    } else {
        if (m_groupBoxAjout)
            m_groupBoxAjout->show();

        if (m_groupBoxListe)
            m_groupBoxListe->show();

        if (m_stackedWidgetMetiers)
            m_stackedWidgetMetiers->hide();
    }
}
void bateaux::retourAuTableau()
{
    // Ne jamais vider / régénérer la checklist ici
    echangerGroupBoxEtStackedWidget(false);

    // Juste mettre à jour la status bar
    verifierChecklistIncomplete();
}
// ═══════════════════════════════════════════════════════════════════════
//  CHECKLIST
// ═══════════════════════════════════════════════════════════════════════
void bateaux::ouvrirChecklistPourBateau(int bateauId, const QString &bateauNom)
{
    Bateau bateau = trouverBateauParId(bateauId);

    QString riskLevel = "FAIBLE";

    QJsonObject prediction = executerPredictionIA(bateau);
    if (!prediction.contains("error") && prediction.contains("risk_level")) {
        riskLevel = prediction.value("risk_level").toString();
    }

    QJsonObject rootOld = lireChecklistFichier(bateauId);
    QJsonArray oldItems = rootOld.value("items").toArray();

    QString oldRisk = rootOld.value("risk_level").toString();
    double oldTemp = rootOld.value("temperature").toDouble();
    double oldPression = rootOld.value("pression").toDouble();
    int oldNbMaint = rootOld.value("nb_maintenances").toInt();
    QString oldStatut = rootOld.value("statut").toString();

    bool memeDonnees =
        !oldItems.isEmpty() &&
        oldRisk == riskLevel &&
        qAbs(oldTemp - bateau.temperatureMoteur) < 0.01 &&
        qAbs(oldPression - bateau.pressionHuile) < 0.01 &&
        oldNbMaint == bateau.nbMaintenances &&
        oldStatut == bateau.statut;

    if (memeDonnees) {
        chargerChecklistDepuisFichier(bateauId, bateauNom);
        return;
    }

    QJsonObject result = executerChecklistChatbot(bateau, riskLevel);

    echangerGroupBoxEtStackedWidget(true);

    if (m_stackedWidgetMetiers)
        m_stackedWidgetMetiers->setCurrentIndex(0);

    if (m_labelChecklistTitre) {
        m_labelChecklistTitre->setText(
            "📋 CHECKLIST INTELLIGENTE : " + bateauNom +
            " (ID: " + QString::number(bateauId) + ")"
            );
    }

    if (!m_listWidgetChecklist)
        return;

    m_listWidgetChecklist->clear();

    if (result.contains("error")) {
        m_listWidgetChecklist->addItem("Erreur chatbot : " + result.value("error").toString());
        return;
    }

    QString message = result.value("message").toString();
    QJsonArray reasons = result.value("reasons").toArray();
    QJsonArray checklist = result.value("checklist").toArray();

    if (!message.isEmpty()) {
        QListWidgetItem *introItem = new QListWidgetItem("🤖 " + message);
        introItem->setFlags(introItem->flags() & ~Qt::ItemIsSelectable);
        m_listWidgetChecklist->addItem(introItem);
    }

    if (!reasons.isEmpty()) {
        QString raisonsTexte = "📌 Motifs : ";
        for (int i = 0; i < reasons.size(); ++i) {
            raisonsTexte += reasons[i].toString();
            if (i < reasons.size() - 1)
                raisonsTexte += ", ";
        }

        QListWidgetItem *reasonsItem = new QListWidgetItem(raisonsTexte);
        reasonsItem->setFlags(reasonsItem->flags() & ~Qt::ItemIsSelectable);
        m_listWidgetChecklist->addItem(reasonsItem);
    }

    QJsonObject root;
    QJsonArray newItems;

    root["bateau_id"] = bateauId;
    root["bateau_nom"] = bateauNom;
    root["risk_level"] = riskLevel;
    root["temperature"] = bateau.temperatureMoteur;
    root["pression"] = bateau.pressionHuile;
    root["nb_maintenances"] = bateau.nbMaintenances;
    root["statut"] = bateau.statut;
    root["message"] = message;
    root["reasons"] = reasons;

    for (int i = 0; i < checklist.size(); ++i) {
        QString texte = checklist[i].toString();

        QJsonObject itemJson;
        itemJson["text"] = texte;
        itemJson["checked"] = false;
        newItems.append(itemJson);

        QListWidgetItem *listItem = new QListWidgetItem();

        QWidget *widgetItem = new QWidget();
        QHBoxLayout *layoutItem = new QHBoxLayout(widgetItem);
        layoutItem->setContentsMargins(10, 8, 10, 8);
        layoutItem->setSpacing(12);

        QCheckBox *checkBox = new QCheckBox();

        QLabel *labelText = new QLabel(texte);
        labelText->setWordWrap(true);
        labelText->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        labelText->setStyleSheet(
            "font-size: 16px;"
            "color: #111111;"
            "font-weight: 600;"
            "background: transparent;"
            );

        connect(checkBox, &QCheckBox::toggled, this, [labelText](bool checked) {
            if (checked) {
                labelText->setStyleSheet(
                    "font-size: 16px;"
                    "color: #1E8449;"
                    "text-decoration: line-through;"
                    "font-weight: 600;"
                    "background: transparent;"
                    );
            } else {
                labelText->setStyleSheet(
                    "font-size: 16px;"
                    "color: #111111;"
                    "font-weight: 600;"
                    "background: transparent;"
                    );
            }
        });

        layoutItem->addWidget(checkBox, 0, Qt::AlignTop);
        layoutItem->addWidget(labelText, 1);

        widgetItem->setMinimumHeight(44);
        listItem->setSizeHint(widgetItem->sizeHint());

        m_listWidgetChecklist->addItem(listItem);
        m_listWidgetChecklist->setItemWidget(listItem, widgetItem);
    }

    root["items"] = newItems;
    sauvegarderChecklistFichier(bateauId, root);

    if (m_btnChecklistToutCocher) {
        disconnect(m_btnChecklistToutCocher, &QPushButton::clicked, nullptr, nullptr);

        connect(m_btnChecklistToutCocher, &QPushButton::clicked, [this]() {
            for (int i = 0; i < m_listWidgetChecklist->count(); ++i) {
                QListWidgetItem *item = m_listWidgetChecklist->item(i);
                QWidget *widget = m_listWidgetChecklist->itemWidget(item);

                if (!widget)
                    continue;

                QCheckBox *checkBox = widget->findChild<QCheckBox*>();

                if (checkBox && !checkBox->isChecked())
                    checkBox->setChecked(true);
            }
        });
    }

    if (m_btnChecklistRetour) {
        disconnect(m_btnChecklistRetour, &QPushButton::clicked, nullptr, nullptr);
        connect(m_btnChecklistRetour, &QPushButton::clicked,
                this, &bateaux::retourAuTableau);
    }

    verifierChecklistIncomplete();
}// ═══════════════════════════════════════════════════════════════════════
//  PREDICTION
// ═══════════════════════════════════════════════════════════════════════
int bateaux::calculerRisquePanne(const Bateau &b)
{
    int risque = 0;

    // Age (max 35%)
    int age = QDate::currentDate().year() - b.dateAcquisition.year();
    risque += qMin(age * 7, 35);

    // Capacité (max 20%)
    int cap = (int)b.capacite;
    if      (cap > 5000) risque += 20;
    else if (cap > 3000) risque += 15;
    else if (cap > 1000) risque += 10;
    else                 risque += 5;

    // Nombre de maintenances (max 15%)
    QSqlQuery mQ;
    mQ.prepare("SELECT COUNT(*) FROM historique_maintenance WHERE bateau_id=:id");
    mQ.bindValue(":id", b.id);
    int nbM = 0;
    if (mQ.exec() && mQ.next()) nbM = mQ.value(0).toInt();
    risque += qMin(nbM * 2, 15);

    // Jours depuis dernière maintenance (max 20%)
    QSqlQuery lmQ;
    lmQ.prepare("SELECT MAX(date_maintenance) FROM historique_maintenance WHERE bateau_id=:id");
    lmQ.bindValue(":id", b.id);
    if (lmQ.exec() && lmQ.next() && !lmQ.value(0).isNull()) {
        int jours = lmQ.value(0).toDate().daysTo(QDate::currentDate());
        risque += qMin(jours / 30, 20);
    } else {
        risque += 20;
    }

    // Statut (max 30%)
    if (b.statut.contains("maintenance")) risque += 20;
    if (b.statut.contains("inactif"))     risque += 30;
    if (b.statut.contains("mer"))         risque += 5;

    return qMin(risque, 100);
}

void bateaux::ouvrirPredictionPourBateau(int bateauId, const QString& bateauNom)
{
    Bateau bateau = trouverBateauParId(bateauId);

    echangerGroupBoxEtStackedWidget(true);

    if (m_stackedWidgetMetiers)
        m_stackedWidgetMetiers->setCurrentIndex(1);

    if (m_labelPredictionTitre)
        m_labelPredictionTitre->setText("🔮 PRÉDICTION IA : " + bateauNom +
                                        " (ID: " + QString::number(bateauId) + ")");

    QJsonObject result = executerPredictionIA(bateau);

    if (result.contains("error")) {
        if (m_textEditFacteurs) {
            m_textEditFacteurs->setHtml("<b>Erreur IA :</b><br>" +
                                        result.value("error").toString().toHtmlEscaped());
        }
        if (m_progressBarRisque)
            m_progressBarRisque->setValue(0);
        return;
    }

    int prediction = result.value("prediction").toInt();
    double probability = result.value("probability").toDouble();
    QString riskLevel = result.value("risk_level").toString();
    int risque = qRound(probability * 100.0);

    QString couleur = "green";
    QString icone = "🟢";
    QString recommandation = "Surveillance normale.";

    if (riskLevel == "ELEVE") {
        couleur = "red";
        icone = "🔴";
        recommandation = "Inspection immédiate recommandée. Vérifier moteur et huile.";
    }
    else if (riskLevel == "MOYEN") {
        couleur = "darkorange";
        icone = "🟠";
        recommandation = "Planifier une maintenance préventive rapidement.";
    }

    QString derniereMaint = bateau.dateDerniereMaintenance.isValid()
                                ? bateau.dateDerniereMaintenance.toString("dd/MM/yyyy")
                                : "Non renseignée";

    QString facteurs = QString(
                           "<html><body style='font-family:Arial; font-size:14px; color:#1F2D3D;'>"
                           "<h3>📋 ANALYSE IA</h3>"
                           "<p><b>Type :</b> %1</p>"
                           "<p><b>Capacité :</b> %2</p>"
                           "<p><b>Température moteur :</b> %3</p>"
                           "<p><b>Pression huile :</b> %4</p>"
                           "<p><b>Maintenances :</b> %5</p>"
                           "<p><b>Dernière maintenance :</b> %6</p>"
                           "<hr>"
                           "<p><b>%7 PRÉDICTION :</b> <span style='color:%8;'>%9</span></p>"
                           "<p><b>Probabilité :</b> %10%</p>"
                           "<p><b>Niveau :</b> %11</p>"
                           "<p><b>Recommandation :</b><br>%12</p>"
                           "</body></html>"
                           )
                           .arg(bateau.type)
                           .arg(QString::number(bateau.capacite))
                           .arg(QString::number(bateau.temperatureMoteur))
                           .arg(QString::number(bateau.pressionHuile))
                           .arg(QString::number(bateau.nbMaintenances))
                           .arg(derniereMaint)
                           .arg(icone)
                           .arg(couleur)
                           .arg(prediction == 1 ? "PANNE POSSIBLE" : "RAS")
                           .arg(QString::number(risque))
                           .arg(riskLevel)
                           .arg(recommandation);

    if (m_textEditFacteurs)
        m_textEditFacteurs->setHtml(facteurs);

    if (m_progressBarRisque)
        m_progressBarRisque->setValue(risque);

    animerJaugeRisque(risque);
    if (m_graphicsViewPrediction) {
        QGraphicsScene *scene = new QGraphicsScene(m_page);
        m_graphicsViewPrediction->setScene(scene);
        m_graphicsViewPrediction->setRenderHint(QPainter::Antialiasing);
        m_graphicsViewPrediction->setStyleSheet("background: transparent;");

        int size = 280;
        int angle = (risque * 360) / 100;

        QGraphicsEllipseItem *background = new QGraphicsEllipseItem(0, 0, size, size);
        background->setBrush(QBrush(QColor(240, 240, 240)));
        background->setPen(QPen(Qt::gray, 2));
        scene->addItem(background);

        QGraphicsPathItem *arc = new QGraphicsPathItem();
        QPainterPath path;
        path.arcMoveTo(0, 0, size, size, 90);
        path.arcTo(0, 0, size, size, 90, -angle);
        arc->setPath(path);

        QPen pen;
        pen.setWidth(22);

        if (riskLevel == "ELEVE")
            pen.setColor(Qt::red);
        else if (riskLevel == "MOYEN")
            pen.setColor(QColor(230, 126, 34));
        else
            pen.setColor(QColor(46, 204, 113));

        arc->setPen(pen);
        scene->addItem(arc);

        QGraphicsTextItem *text = new QGraphicsTextItem(QString("%1%").arg(risque));
        text->setFont(QFont("Arial", 28, QFont::Bold));
        text->setDefaultTextColor(pen.color());
        text->setPos(size / 2 - 40, size / 2 - 20);
        scene->addItem(text);

        QGraphicsTextItem *niveauText = new QGraphicsTextItem(riskLevel);
        niveauText->setFont(QFont("Arial", 12, QFont::Bold));
        niveauText->setDefaultTextColor(Qt::gray);
        niveauText->setPos(size / 2 - 35, size / 2 + 15);
        scene->addItem(niveauText);

        scene->setSceneRect(0, 0, size, size);
        m_graphicsViewPrediction->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    }
}// ═══════════════════════════════════════════════════════════════════════
//  SEARCH & SORT
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onRechercheChanged(const QString &text)
{
    if (!m_tableWidget) return;
    QString t = text.toLower();
    for (int row = 0; row < m_tableWidget->rowCount(); ++row) {
        bool show = false;
        for (int col = 0; col < m_tableWidget->columnCount(); ++col) {
            QTableWidgetItem *it = m_tableWidget->item(row, col);
            if (it && it->text().toLower().contains(t)) { show = true; break; }
        }
        m_tableWidget->setRowHidden(row, !show);
    }
}

void bateaux::onTriChanged(int index)
{
    switch (index) {
    case 0: std::sort(bateauxList.begin(), bateauxList.end(), [](const Bateau &a, const Bateau &b){ return a.nom < b.nom; }); break;
    case 1: std::sort(bateauxList.begin(), bateauxList.end(), [](const Bateau &a, const Bateau &b){ return a.nom > b.nom; }); break;
    case 2:
        std::sort(bateauxList.begin(), bateauxList.end(),
                  [](const Bateau &a, const Bateau &b){
                      return a.capacite < b.capacite;
                  });
        break;

    case 3:
        std::sort(bateauxList.begin(), bateauxList.end(),
                  [](const Bateau &a, const Bateau &b){
                      return a.capacite > b.capacite;
                  });
        break;
    case 4: std::sort(bateauxList.begin(), bateauxList.end(), [](const Bateau &a, const Bateau &b){ return a.dateAcquisition < b.dateAcquisition; }); break;
    case 5: std::sort(bateauxList.begin(), bateauxList.end(), [](const Bateau &a, const Bateau &b){ return a.dateAcquisition > b.dateAcquisition; }); break;
    case 6: std::sort(bateauxList.begin(), bateauxList.end(), [](const Bateau &a, const Bateau &b){ return a.statut < b.statut; }); break;
    }
    loadToTable();
}

void bateaux::onResetFiltres()
{
    if (m_lineEditRecherche) m_lineEditRecherche->clear();
    if (m_comboTri)          m_comboTri->setCurrentIndex(0);
    loadToTable();
}

// ═══════════════════════════════════════════════════════════════════════
//  STATS
// ═══════════════════════════════════════════════════════════════════════
void bateaux::updateStats()
{
    int total=0, actifs=0, enMer=0, maintenance=0;
    for (const Bateau &b : bateauxList) {
        ++total;
        if      (b.statut.contains("Actif"))       ++actifs;
        else if (b.statut.contains("mer"))          ++enMer;
        else if (b.statut.contains("maintenance"))  ++maintenance;
    }
    if (m_labelTotalCount)       m_labelTotalCount->setText(QString::number(total));
    if (m_labelActifsCount)      m_labelActifsCount->setText(QString::number(actifs));
    if (m_labelEnMerCount)       m_labelEnMerCount->setText(QString::number(enMer));
    if (m_labelMaintenanceCount) m_labelMaintenanceCount->setText(QString::number(maintenance));
}

// ═══════════════════════════════════════════════════════════════════════
//  CLEAR FORM
// ═══════════════════════════════════════════════════════════════════════
void bateaux::clearForm()
{
    if (m_lineEditNom) m_lineEditNom->clear();
    if (m_comboType) m_comboType->setCurrentIndex(0);
    if (m_lineEditCapacite) m_lineEditCapacite->clear();

    // 🆕 Champs métiers
    if (m_lineEditPoids) m_lineEditPoids->clear();
    if (m_spinTemperature) m_spinTemperature->setValue(0.0);
    if (m_spinPression) m_spinPression->setValue(0.0);

    if (m_dateEditAcquisition)
        m_dateEditAcquisition->setDate(QDate::currentDate());

    if (m_comboStatut)
        m_comboStatut->setCurrentIndex(0);
}
// ═══════════════════════════════════════════════════════════════════════
//  STATUT CHANGE → maintenance prompt
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onStatutChanged()
{
    if (!m_comboStatut)
        return;

    QString s = m_comboStatut->currentText().toLower();

    if (s.contains("maintenance") && currentBateauId != -1) {
        if (QMessageBox::question(
                m_page,
                "🔧 Enregistrement maintenance",
                "Voulez-vous enregistrer cette maintenance ?",
                QMessageBox::Yes | QMessageBox::No
                ) == QMessageBox::Yes)
        {
            ajouterMaintenance(currentBateauId);
        }
    }
}
// ═══════════════════════════════════════════════════════════════════════
//  EXPORT PDF
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onExporterClicked() { exporterVersPDF(); }

void bateaux::exporterVersPDF()
{
    QString fileName = QFileDialog::getSaveFileName(
        m_page, "Exporter en PDF",
        QDir::homePath() + "/bateaux.pdf", "Fichiers PDF (*.pdf)");
    if (fileName.isEmpty()) return;

    QString text;
    text += "================================================================================\n";
    text += "                         PORT MANAGER PRO - Liste des Bateaux\n";
    text += "================================================================================\n\n";
    text += "Date : " + QDate::currentDate().toString("dd/MM/yyyy") + "\n";
    text += "Nombre de bateaux : " + QString::number(bateauxList.size()) + "\n\n";
    text += "--------------------------------------------------------------------------------\n";
    text += QString("%1 | %2 | %3 | %4 | %5 | %6\n")
                .arg("ID",5).arg("NOM",20).arg("TYPE",12)
                .arg("CAPACITE",10).arg("DATE",12).arg("STATUT",15);
    text += "--------------------------------------------------------------------------------\n";

    int total=0,actifs=0,enMer=0,maint=0,inactifs=0;
    for (const Bateau &b : bateauxList) {
        ++total;
        if      (b.statut.contains("Actif"))       ++actifs;
        else if (b.statut.contains("mer"))          ++enMer;
        else if (b.statut.contains("maintenance"))  ++maint;
        else ++inactifs;
        text += QString("%1 | %2 | %3 | %4 | %5 | %6\n")
                    .arg(b.id,5)
                    .arg(b.nom.left(20),20)
                    .arg(b.type.left(12),12)
                    .arg(b.capacite,10)
                    .arg(b.dateAcquisition.toString("dd/MM/yyyy"),12)
                    .arg(b.statut.left(15),15);
    }
    text += "--------------------------------------------------------------------------------\n\n";
    text += QString("Total:%1  Actifs:%2  En mer:%3  Maint:%4  Inactifs:%5\n")
                .arg(total).arg(actifs).arg(enMer).arg(maint).arg(inactifs);
    text += "================================================================================\n";
    text += "Généré par Port Manager Pro - " + QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss") + "\n";

    QTextDocument doc;
    doc.setDefaultFont(QFont("Courier New", 10));
    doc.setPlainText(text);

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(20,20,20,20));
    doc.print(&printer);

    QMessageBox::information(m_page, "Succès",
                             "Rapport exporté vers:\n" + fileName);
}

// ═══════════════════════════════════════════════════════════════════════
//  STATISTICS DIALOG
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onStatistiquesClicked()
{
    int total=0,actifs=0,enMer=0,maint=0,inactifs=0;
    for (const Bateau &b : bateauxList) {
        ++total;
        if      (b.statut.contains("Actif"))       ++actifs;
        else if (b.statut.contains("mer"))          ++enMer;
        else if (b.statut.contains("maintenance"))  ++maint;
        else ++inactifs;
    }

    QDialog dialog(m_page);
    dialog.setWindowTitle("📊 Statistiques Bateaux");
    dialog.setMinimumSize(900, 550);
    dialog.setStyleSheet("QDialog { background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #1a2a3a,stop:1 #0f1a24); }");

    QVBoxLayout *mainLay = new QVBoxLayout(&dialog);
    mainLay->setSpacing(20);
    mainLay->setContentsMargins(20,20,20,20);

    QLabel *title = new QLabel("📊 STATISTIQUES BATEAUX");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:28px;font-weight:bold;color:#FFD700;padding:15px;");
    mainLay->addWidget(title);

    QHBoxLayout *chartsLay = new QHBoxLayout();

    // Pie chart
    QChart *pieChart = new QChart();
    pieChart->setTitle("Répartition par Statut");
    pieChart->setTitleBrush(QBrush(QColor("#FFD700")));
    pieChart->setBackgroundBrush(QBrush(QColor(30,40,50)));
    pieChart->setAnimationOptions(QChart::SeriesAnimations);

    QPieSeries *pie = new QPieSeries();
    if (actifs   > 0) pie->append("Actifs",      actifs);
    if (enMer    > 0) pie->append("En mer",       enMer);
    if (maint    > 0) pie->append("Maintenance",  maint);
    if (inactifs > 0) pie->append("Inactifs",     inactifs);

    QList<QColor> cols = {QColor(46,204,113),QColor(52,152,219),QColor(230,126,34),QColor(231,76,60)};
    auto slices = pie->slices();
    for (int i = 0; i < slices.size(); ++i) {
        slices[i]->setBrush(cols[i % cols.size()]);
        slices[i]->setLabelVisible(true);
        slices[i]->setLabelColor(Qt::white);
    }
    pieChart->addSeries(pie);
    pieChart->legend()->setLabelColor(Qt::white);

    QChartView *pieView = new QChartView(pieChart);
    pieView->setRenderHint(QPainter::Antialiasing);
    pieView->setMinimumSize(400,400);

    // Bar chart
    QChart *barChart = new QChart();
    barChart->setTitle("Comparaison des Statuts");
    barChart->setTitleBrush(QBrush(QColor("#FFD700")));
    barChart->setBackgroundBrush(QBrush(QColor(30,40,50)));
    barChart->setAnimationOptions(QChart::SeriesAnimations);

    QBarSeries *barSeries = new QBarSeries();
    QBarSet    *barSet    = new QBarSet("Bateaux");
    *barSet << actifs << enMer << maint << inactifs;
    barSet->setColor(QColor(52,152,219));
    barSeries->append(barSet);
    barChart->addSeries(barSeries);

    QBarCategoryAxis *axX = new QBarCategoryAxis();
    axX->append({"Actifs","En mer","Maint.","Inactifs"});
    axX->setLabelsColor(Qt::white);
    barChart->addAxis(axX, Qt::AlignBottom);
    barSeries->attachAxis(axX);

    int mx = std::max({actifs, enMer, maint, inactifs, 1});
    QValueAxis *axY = new QValueAxis();
    axY->setRange(0, mx + 1);
    axY->setLabelsColor(Qt::white);
    barChart->addAxis(axY, Qt::AlignLeft);
    barSeries->attachAxis(axY);

    QChartView *barView = new QChartView(barChart);
    barView->setRenderHint(QPainter::Antialiasing);
    barView->setMinimumSize(400,400);

    chartsLay->addWidget(pieView);
    chartsLay->addWidget(barView);
    mainLay->addLayout(chartsLay);

    QPushButton *closeBtn = new QPushButton("Fermer");
    closeBtn->setStyleSheet("QPushButton{background:#2E8BC0;color:white;border-radius:8px;padding:10px 20px;font-size:14px;}"
                            "QPushButton:hover{background:#1E5A8E;}");
    connect(closeBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    mainLay->addWidget(closeBtn, 0, Qt::AlignCenter);

    dialog.exec();
}

// ═══════════════════════════════════════════════════════════════════════
//  PREDICTION / CHECKLIST (toolbar-triggered)
// ═══════════════════════════════════════════════════════════════════════
void bateaux::onPredictionClicked()
{
    if (currentBateauId == -1) {
        QMessageBox::warning(m_page, "Aucun bateau",
                             "Sélectionnez un bateau dans la liste.");
        return;
    }
    QSqlQuery q;
    q.prepare("SELECT nom FROM bateaux WHERE id=:id");
    q.bindValue(":id", currentBateauId);
    QString nom;
    if (q.exec() && q.next()) nom = q.value(0).toString();
    ouvrirPredictionPourBateau(currentBateauId, nom);
}

void bateaux::onChecklistClicked()
{
    if (currentBateauId == -1) {
        QMessageBox::warning(m_page, "Aucun bateau",
                             "Sélectionnez un bateau dans la liste.");
        return;
    }
    QSqlQuery q;
    q.prepare("SELECT nom FROM bateaux WHERE id=:id");
    q.bindValue(":id", currentBateauId);
    QString nom;
    if (q.exec() && q.next()) nom = q.value(0).toString();
    ouvrirChecklistPourBateau(currentBateauId, nom);}

// ═══════════════════════════════════════════════════════════════════════
//  CHECKLIST INCOMPLETE CHECK  (called by employees when switching page)
// ═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════
//  DB HELPERS
// ═══════════════════════════════════════════════════════════════════════
void bateaux::initialiserChecklistParDefaut(int bateauId)
{
    const QStringList items = {
        "Vérifier niveau d'huile moteur", "Contrôler pression des pneus",
        "Tester les feux de navigation",  "Vérifier les extincteurs",
        "Contrôler les batteries",        "Inspecter les câbles électriques",
        "Nettoyer les filtres à carburant","Vérifier le système de refroidissement",
        "Tester la radio VHF",            "Contrôler les équipements de sécurité"
    };
    for (const QString &item : items) {
        QSqlQuery q;
        q.prepare("INSERT INTO checklists (id, bateau_id, date_checklist, categorie, item, statut, commentaire) "
                  "VALUES (checklists_seq.NEXTVAL,:bid,SYSDATE,:cat,:item,:statut,:com)");
        q.bindValue(":bid",    bateauId);
        q.bindValue(":cat",    "Sécurité");
        q.bindValue(":item",   item);
        q.bindValue(":statut", "À vérifier ⚠️");
        q.bindValue(":com",    "");
        q.exec();
    }
}

void bateaux::ajouterMaintenance(int bateauId)
{
    QSqlQuery q;

    q.prepare(
        "UPDATE bateaux "
        "SET nb_maintenances = NVL(nb_maintenances, 0) + 1, "
        "date_derniere_maintenance = SYSDATE "
        "WHERE id = :id"
        );

    q.bindValue(":id", bateauId);

    if (!q.exec()) {
        QMessageBox::critical(
            m_page,
            "Erreur",
            "Erreur lors de l'ajout de maintenance :\n" + q.lastError().text()
            );
        return;
    }

    QMessageBox::information(
        m_page,
        "Succès",
        "✅ Maintenance ajoutée avec succès."
        );

    loadToTable();
    verifierChecklistIncomplete();
}
// ═══════════════════════════════════════════════════════════════════════
//  GAUGE ANIMATION
// ═══════════════════════════════════════════════════════════════════════
void bateaux::animerJaugeRisque(int valeurCible)
{
    if (!m_progressBarRisque)
        return;

    QPropertyAnimation *animation =
        new QPropertyAnimation(m_progressBarRisque, "value", this);

    animation->setDuration(1000);
    animation->setStartValue(0);
    animation->setEndValue(valeurCible);
    animation->setEasingCurve(QEasingCurve::OutBounce);
    animation->start(QPropertyAnimation::DeleteWhenStopped);
}void bateaux::onMesurerPoidsClicked()
{
    if (!m_lineEditPoids || !m_lineEditCapacite)
        return;

    bool capaciteOk = false;
    double capacite = m_lineEditCapacite->text().trimmed().toDouble(&capaciteOk);

    if (!capaciteOk || capacite <= 0) {
        QMessageBox::warning(m_page, "Capacité requise",
                             "Veuillez saisir une capacité valide.");
        return;
    }

    if (!m_arduino || !m_arduino->isConnected()) {
        m_lineEditPoids->setText("Erreur COM");
        QMessageBox::critical(m_page, "Arduino", "Arduino non connecté.");
        return;
    }

    QDialog dialog(m_page);
    dialog.setWindowTitle("⚖️ Contrôle de poids");
    dialog.setModal(true);
    dialog.resize(600, 500);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    QLabel *valueLabel = new QLabel("0.0 g");
    valueLabel->setAlignment(Qt::AlignCenter);
    valueLabel->setStyleSheet("font-size:30px;font-weight:bold;color:#2E8BC0;");
    layout->addWidget(valueLabel);

    QProgressBar *bar = new QProgressBar();
    bar->setRange(0, 150);
    bar->setValue(0);
    bar->setFormat("%p%");
    layout->addWidget(bar);

    QLabel *stateLabel = new QLabel("En attente de mesure...");
    stateLabel->setAlignment(Qt::AlignCenter);
    stateLabel->setStyleSheet("font-size:14px;font-weight:bold;color:#555;");
    layout->addWidget(stateLabel);

    QLabel *policeImage = new QLabel();
    policeImage->setAlignment(Qt::AlignCenter);
    policeImage->setMinimumHeight(180);
    layout->addWidget(policeImage);

    QPixmap okPix(":/police_ok.png");
    if (!okPix.isNull()) {
        policeImage->setPixmap(okPix.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        policeImage->setText("👮‍♂️");
        policeImage->setStyleSheet("font-size:70px;");
    }

    QPushButton *save = new QPushButton("✅ Enregistrer");
    QPushButton *cancel = new QPushButton("❌ Annuler");

    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addWidget(save);
    buttonsLayout->addWidget(cancel);
    layout->addLayout(buttonsLayout);

    double currentWeight = 0.0;
    bool wasOver = false;

    QTimer timer;

    connect(&timer, &QTimer::timeout, &dialog,
            [this,
             &currentWeight,
             &wasOver,
             valueLabel,
             stateLabel,
             bar,
             policeImage,
             capacite]() {

                QString line = m_arduino->readLine();
                if (line.isEmpty())
                    return;

                bool ok = false;
                double val = line.toDouble(&ok);
                if (!ok)
                    return;

                currentWeight = val;
                valueLabel->setText(QString::number(val, 'f', 1) + " g");

                double percent = (val / capacite) * 100.0;
                if (percent < 0)
                    percent = 0;
                if (percent > 150)
                    percent = 150;

                bar->setValue(static_cast<int>(percent));

                if (val > capacite) {
                    stateLabel->setText("🚨 Capacité maximale dépassée !");
                    stateLabel->setStyleSheet("font-size:14px;font-weight:bold;color:#E74C3C;");
                    valueLabel->setStyleSheet("font-size:30px;font-weight:bold;color:#E74C3C;");

                    QPixmap angry(":/police_angry.png");
                    if (!angry.isNull()) {
                        policeImage->setPixmap(angry.scaled(170, 170, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    } else {
                        policeImage->setText("👮‍♂️🚨");
                        policeImage->setStyleSheet("font-size:70px;");
                    }

                    if (!wasOver) {
                        QPropertyAnimation *shake = new QPropertyAnimation(policeImage, "pos");
                        QPoint p = policeImage->pos();

                        shake->setDuration(300);
                        shake->setKeyValueAt(0.00, p);
                        shake->setKeyValueAt(0.25, p + QPoint(-10, 0));
                        shake->setKeyValueAt(0.50, p + QPoint(10, 0));
                        shake->setKeyValueAt(0.75, p + QPoint(-10, 0));
                        shake->setKeyValueAt(1.00, p);
                        shake->start(QAbstractAnimation::DeleteWhenStopped);
                    }

                    wasOver = true;
                    m_arduino->sendCommand("B\n");
                } else {
                    stateLabel->setText("✅ Poids autorisé");
                    stateLabel->setStyleSheet("font-size:14px;font-weight:bold;color:#27AE60;");
                    valueLabel->setStyleSheet("font-size:30px;font-weight:bold;color:#27AE60;");

                    QPixmap okNormal(":/police_ok.png");
                    if (!okNormal.isNull()) {
                        policeImage->setPixmap(okNormal.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    } else {
                        policeImage->setText("👮‍♂️");
                        policeImage->setStyleSheet("font-size:70px;");
                    }

                    wasOver = false;
                    m_arduino->sendCommand("S\n");
                }
            });

    connect(save, &QPushButton::clicked, &dialog,
            [this, &dialog, &currentWeight]() {
                m_lineEditPoids->setText(QString::number(currentWeight, 'f', 1));
                if (m_arduino && m_arduino->isConnected())
                    m_arduino->sendCommand("S\n");
                dialog.accept();
            });

    connect(cancel, &QPushButton::clicked, &dialog,
            [this, &dialog]() {
                if (m_arduino && m_arduino->isConnected())
                    m_arduino->sendCommand("S\n");
                dialog.reject();
            });

    timer.start(150);
    dialog.exec();
    timer.stop();

    if (m_arduino && m_arduino->isConnected())
        m_arduino->sendCommand("S\n");
}
QString bateaux::niveauRisqueDepuisProbabilite(double probability) const
{
    if (probability >= 0.75)
        return "ELEVE";

    if (probability >= 0.45)
        return "MOYEN";

    return "FAIBLE";
}

QJsonObject bateaux::executerPredictionIA(const Bateau &b)
{
    QString pythonExe = "python";
    QString scriptPath = "C:/Users/Administrator/Desktop/boat_ai_project/predict_from_qt.py";

    double age = b.dateAcquisition.isValid()
                     ? b.dateAcquisition.daysTo(QDate::currentDate()) / 365.0
                     : 0.0;

    double joursMaint = b.dateDerniereMaintenance.isValid()
                            ? b.dateDerniereMaintenance.daysTo(QDate::currentDate())
                            : 999.0;

    QStringList args;
    args << scriptPath
         << QString::number(b.capacite)
         << QString::number(b.temperatureMoteur)
         << QString::number(b.pressionHuile)
         << QString::number(b.nbMaintenances)
         << QString::number(age)
         << QString::number(joursMaint);

    QProcess process;
    process.start(pythonExe, args);
    process.waitForFinished(15000);

    QString stdOut = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    QString stdErr = QString::fromUtf8(process.readAllStandardError()).trimmed();

    if (!stdErr.isEmpty()) {
        return QJsonObject{{"error", stdErr}};
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(stdOut.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        return QJsonObject{{"error", "Réponse Python invalide: " + stdOut}};
    }

    return doc.object();
}

QJsonObject bateaux::executerChecklistChatbot(const Bateau &b, const QString &riskLevel)
{
    QString pythonExe = "python";
    QString scriptPath = "C:/Users/Administrator/Desktop/boat_ai_project/boat_chatbot.py";

    double joursMaint = b.dateDerniereMaintenance.isValid()
                            ? b.dateDerniereMaintenance.daysTo(QDate::currentDate())
                            : 999.0;

    QStringList args;
    args << scriptPath
         << b.nom
         << QString::number(b.temperatureMoteur)
         << QString::number(b.pressionHuile)
         << QString::number(b.nbMaintenances)
         << b.statut
         << QString::number((int)joursMaint)
         << riskLevel;

    QProcess process;
    process.start(pythonExe, args);
    process.waitForFinished(15000);

    QString stdOut = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    QString stdErr = QString::fromUtf8(process.readAllStandardError()).trimmed();

    if (!stdErr.isEmpty()) {
        return QJsonObject{{"error", stdErr}};
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(stdOut.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        return QJsonObject{{"error", "Réponse chatbot invalide: " + stdOut}};
    }

    return doc.object();
}

void bateaux::verifierChecklistIncomplete()
{
    int nbIncomplets = 0;

    for (const Bateau &b : bateauxList) {
        QJsonObject root = lireChecklistFichier(b.id);
        QJsonArray items = root.value("items").toArray();

        if (items.isEmpty()) {
            nbIncomplets++;
            continue;
        }

        bool incomplet = false;

        for (int i = 0; i < items.size(); ++i) {
            QJsonObject item = items[i].toObject();

            if (!item.value("checked").toBool(false)) {
                incomplet = true;
                break;
            }
        }

        if (incomplet)
            nbIncomplets++;
    }

    if (nbIncomplets > 0) {
        updateStatusBar(
            QString("⚠️ %1 bateau(x) avec checklist incomplète").arg(nbIncomplets),
            0
            );
    } else {
        updateStatusBar("✅ Toutes les checklists sont complètes", 0);
    }
}

void bateaux::sauvegarderEtatChecklist(int bateauId, int index, bool checked)
{
    QJsonObject root = lireChecklistFichier(bateauId);

    if (root.isEmpty() || !root.contains("items")) {
        qDebug() << "Checklist fichier vide ou invalide pour bateau" << bateauId;
        return;
    }

    QJsonArray items = root.value("items").toArray();

    if (index < 0 || index >= items.size()) {
        qDebug() << "Index checklist invalide:" << index;
        return;
    }

    QJsonObject item = items[index].toObject();
    item["checked"] = checked;
    items.replace(index, item);

    root["items"] = items;

    if (!sauvegarderChecklistFichier(bateauId, root)) {
        qDebug() << "Erreur sauvegarde fichier checklist bateau" << bateauId;
        return;
    }

    verifierChecklistIncomplete();
}

void bateaux::updateStatusBar(const QString &message, int timeout)
{
    if (!m_statusBar)
        m_statusBar = m_page->window()->findChild<QStatusBar*>("statusbar");

    if (!m_statusBar)
        return;

    m_statusBar->setStyleSheet(
        "QStatusBar {"
        "background-color: #1F2D3D;"
        "color: white;"
        "font-size: 13px;"
        "font-weight: 600;"
        "padding-left: 10px;"
        "}"
        );

    m_statusBar->show();
    m_statusBar->showMessage(message, timeout);
}

QString bateaux::dossierChecklists() const
{
    QString dirPath = QCoreApplication::applicationDirPath() + "/checklists_bateaux";

    QDir dir(dirPath);
    if (!dir.exists())
        dir.mkpath(".");

    return dirPath;
}

QString bateaux::fichierChecklistBateau(int bateauId) const
{
    return dossierChecklists() + QString("/bateau_%1_checklist.json").arg(bateauId);
}

QJsonObject bateaux::lireChecklistFichier(int bateauId) const
{
    QFile file(fichierChecklistBateau(bateauId));

    if (!file.exists())
        return QJsonObject();

    if (!file.open(QIODevice::ReadOnly))
        return QJsonObject();

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);

    if (error.error != QJsonParseError::NoError || !doc.isObject())
        return QJsonObject();

    return doc.object();
}

bool bateaux::sauvegarderChecklistFichier(int bateauId, const QJsonObject &root)
{
    QFile file(fichierChecklistBateau(bateauId));

    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qDebug() << "Erreur ouverture fichier checklist:" << file.errorString();
        return false;
    }

    QJsonDocument doc(root);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

void bateaux::chargerChecklistDepuisFichier(int bateauId, const QString &bateauNom)
{
    echangerGroupBoxEtStackedWidget(true);

    if (m_stackedWidgetMetiers)
        m_stackedWidgetMetiers->setCurrentIndex(0);

    if (m_labelChecklistTitre) {
        m_labelChecklistTitre->setText(
            "📋 CHECKLIST INTELLIGENTE : " + bateauNom +
            " (ID: " + QString::number(bateauId) + ")"
            );
    }

    if (!m_listWidgetChecklist)
        return;

    m_listWidgetChecklist->clear();

    QJsonObject root = lireChecklistFichier(bateauId);
    QJsonArray items = root.value("items").toArray();

    if (items.isEmpty()) {
        m_listWidgetChecklist->addItem("Aucune checklist trouvée.");
        return;
    }

    for (int i = 0; i < items.size(); ++i) {
        QJsonObject obj = items[i].toObject();

        QString texte = obj.value("text").toString();
        bool checked = obj.value("checked").toBool(false);

        QListWidgetItem *listItem = new QListWidgetItem();

        QWidget *widgetItem = new QWidget();
        QHBoxLayout *layoutItem = new QHBoxLayout(widgetItem);
        layoutItem->setContentsMargins(10, 8, 10, 8);
        layoutItem->setSpacing(12);

        QCheckBox *checkBox = new QCheckBox();
        checkBox->setChecked(checked);

        QLabel *labelText = new QLabel(texte);
        labelText->setWordWrap(true);
        labelText->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

        auto applyStyle = [labelText](bool isChecked) {
            if (isChecked) {
                labelText->setStyleSheet(
                    "font-size: 16px;"
                    "color: #1E8449;"
                    "text-decoration: line-through;"
                    "font-weight: 600;"
                    "background: transparent;"
                    );
            } else {
                labelText->setStyleSheet(
                    "font-size: 16px;"
                    "color: #111111;"
                    "font-weight: 600;"
                    "background: transparent;"
                    );
            }
        };

        applyStyle(checked);

        connect(checkBox, &QCheckBox::toggled,
                this,
                [this, bateauId, i, applyStyle](bool checked) {
                    applyStyle(checked);
                    sauvegarderEtatChecklist(bateauId, i, checked);
                });

        layoutItem->addWidget(checkBox, 0, Qt::AlignTop);
        layoutItem->addWidget(labelText, 1);

        widgetItem->setMinimumHeight(44);
        listItem->setSizeHint(widgetItem->sizeHint());

        m_listWidgetChecklist->addItem(listItem);
        m_listWidgetChecklist->setItemWidget(listItem, widgetItem);
    }

    if (m_btnChecklistToutCocher) {
        disconnect(m_btnChecklistToutCocher, &QPushButton::clicked, nullptr, nullptr);

        connect(m_btnChecklistToutCocher, &QPushButton::clicked, [this]() {
            for (int i = 0; i < m_listWidgetChecklist->count(); ++i) {
                QListWidgetItem *item = m_listWidgetChecklist->item(i);
                QWidget *widget = m_listWidgetChecklist->itemWidget(item);

                if (!widget)
                    continue;

                QCheckBox *checkBox = widget->findChild<QCheckBox*>();

                if (checkBox && !checkBox->isChecked())
                    checkBox->setChecked(true);
            }
        });
    }

    if (m_btnChecklistRetour) {
        disconnect(m_btnChecklistRetour, &QPushButton::clicked, nullptr, nullptr);
        connect(m_btnChecklistRetour, &QPushButton::clicked,
                this, &bateaux::retourAuTableau);
    }

    verifierChecklistIncomplete();
}
