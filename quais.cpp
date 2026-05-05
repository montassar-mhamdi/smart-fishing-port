// ================================================================
//  quais.cpp  –  Port Manager Pro – Gestion des Quais
//  Controller embedded inside page_quais of the main stacked widget.
//
//  Colonnes Oracle attendues dans la table QUAIS :
//    ID_Quai, Nom (numéro), Capacite, Zone, Statut
//  Adapter les noms de colonnes SQL si ta table utilise d'autres noms.
// ================================================================
#include "quais.h"
#include "ui_employees.h"
#include "connexion.h"

#include <QHeaderView>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QDate>
#include <QSqlQuery>
#include <QSqlError>
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QLocale>
#include <QPushButton>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkRequest>
#include <QUrl>
#include <QPixmap>
#include <QPainter>
#include "qrcodegen.hpp"
#include <algorithm>

// ─────────────────────────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────────────────────────
quais::quais(QWidget *page, Ui::employees *sharedUi, QObject *parent)
    : QObject(parent)
    , ui(sharedUi)
    , currentRowId(-1)
    , nextId(1)
    , sortAscending(true)
{
    // ── Configure the quais table ─────────────────────────────────
    ui->tableWidget_quais->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_quais->verticalHeader()->setVisible(false);
    ui->tableWidget_quais->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget_quais->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget_quais->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget_quais->setSortingEnabled(false);  // tri géré manuellement

    updateDateLabel();
    setupConnections();
    loadFromDB();
    switchToAddMode();

    QPushButton *btnQrCode = new QPushButton("QR Code Quai", page);
    btnQrCode->setStyleSheet("background-color: #2E86C1; color: white; font-weight: bold; border-radius: 4px; padding: 5px;");
    ui->statsLayout_q->addWidget(btnQrCode);

    QPushButton *btnMeteo = new QPushButton("Meteo Kelibia", page);
    btnMeteo->setStyleSheet("background-color: #F39C12; color: white; font-weight: bold; border-radius: 4px; padding: 5px;");
    ui->statsLayout_q->addWidget(btnMeteo);

    connect(btnQrCode, &QPushButton::clicked, this, &quais::onQrCodeClicked);
    connect(btnMeteo, &QPushButton::clicked, this, &quais::onMeteoClicked);

    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &quais::onMeteoReply);
}

quais::~quais()
{
    // ui is owned by the employees window – do NOT delete it here.
}

// ─────────────────────────────────────────────────────────────────
//  setupConnections
// ─────────────────────────────────────────────────────────────────
void quais::setupConnections()
{
    // Row selection
    connect(ui->tableWidget_quais, &QTableWidget::itemSelectionChanged,
            this, &quais::onRowSelected);

    // CRUD buttons (all have _q suffix from the UI merge)
    connect(ui->pushButton_ajouter_q,   &QPushButton::clicked, this, &quais::onAjouterClicked);
    connect(ui->pushButton_modifier_q,  &QPushButton::clicked, this, &quais::onModifierClicked);
    connect(ui->pushButton_supprimer_q, &QPushButton::clicked, this, &quais::onSupprimerClicked);
    connect(ui->pushButton_annuler_q,   &QPushButton::clicked, this, &quais::onAnnulerClicked);

    // Fullscreen button was renamed too; since we are now embedded in
    // the main window we simply hide it – connect is kept as a no-op
    // so the button at least does nothing harmful.
    // connect(ui->pushButton_fullscreen_q, ...);  // not applicable in embedded mode

    // Search bar
    connect(ui->lineEdit_recherche_q, &QLineEdit::textChanged,
            this, &quais::onSearchChanged);

    // Export & sort
    connect(ui->pushButton_export,       &QPushButton::clicked, this, &quais::onExportExcel);
    connect(ui->pushButton_tri_capacite, &QPushButton::clicked, this, &quais::onSortByCapacite);
}

// ─────────────────────────────────────────────────────────────────
//  updateDateLabel
// ─────────────────────────────────────────────────────────────────
void quais::updateDateLabel()
{
    QLocale locale(QLocale::French);
    QString dateStr = "📅 " + locale.toString(QDate::currentDate(), "dddd dd MMMM yyyy");
    if (dateStr.length() > 2)
        dateStr[2] = dateStr[2].toUpper();
    ui->label_date_info_q->setText(dateStr);
}

// ─────────────────────────────────────────────────────────────────
//  loadData  –  public refresh entry-point called by employees
// ─────────────────────────────────────────────────────────────────
void quais::loadData()
{
    loadFromDB();
    updateDateLabel();
}

// ─────────────────────────────────────────────────────────────────
//  loadFromDB  –  Charge toute la table depuis Oracle
// ─────────────────────────────────────────────────────────────────
void quais::loadFromDB()
{
    ui->tableWidget_quais->setRowCount(0);
    nextId = 1;

    QSqlQuery query;
    query.prepare(
        "SELECT ID_Quai, Nom, Capacite, Zone, Statut "
        "FROM Quais ORDER BY ID_Quai"
    );

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur BDD",
                              "Impossible de charger les quais :\n" + query.lastError().text());
        return;
    }

    while (query.next()) {
        int     id       = query.value("ID_Quai").toInt();
        QString numero   = query.value("Nom").toString();
        int     capacite = query.value("Capacite").toInt();
        QString zone     = query.value("Zone").toString();
        QString statut   = query.value("Statut").toString();

        int row = ui->tableWidget_quais->rowCount();
        ui->tableWidget_quais->insertRow(row);
        ui->tableWidget_quais->setItem(row, 0, new QTableWidgetItem(QString::number(id)));
        ui->tableWidget_quais->setItem(row, 1, new QTableWidgetItem(numero));
        ui->tableWidget_quais->setItem(row, 2, new QTableWidgetItem(QString::number(capacite)));
        ui->tableWidget_quais->setItem(row, 3, new QTableWidgetItem(zone));
        ui->tableWidget_quais->setItem(row, 4, new QTableWidgetItem(statut));

        if (id >= nextId) nextId = id + 1;
    }

    updateStatistics();
}

// ─────────────────────────────────────────────────────────────────
//  updateStatistics
// ─────────────────────────────────────────────────────────────────
void quais::updateStatistics()
{
    int total         = ui->tableWidget_quais->rowCount();
    int operationnels = 0;
    int maintenance   = 0;
    int totalCapacite = 0;

    for (int i = 0; i < total; ++i) {
        QString statut = ui->tableWidget_quais->item(i, 4)->text();
        int     cap    = ui->tableWidget_quais->item(i, 2)->text().toInt();

        if (statut == "Opérationnel" || statut == "Disponible") operationnels++;
        else if (statut == "Maintenance" || statut == "Occupe") maintenance++;

        totalCapacite += cap;
    }

    ui->label_stat1_value->setText(QString::number(total));
    ui->label_stat2_value->setText(QString::number(operationnels));
    ui->label_stat3_value->setText(QString::number(maintenance));
    ui->label_stat4_value->setText(QString::number(totalCapacite));
}

// ─────────────────────────────────────────────────────────────────
//  clearForm
// ─────────────────────────────────────────────────────────────────
void quais::clearForm()
{
    ui->lineEdit_numero->clear();
    ui->spinBox_capacite->setValue(0);
    ui->lineEdit_zone->clear();
    ui->comboBox_statut->setCurrentIndex(0);
}

// ─────────────────────────────────────────────────────────────────
//  switchToAddMode / switchToEditMode
// ─────────────────────────────────────────────────────────────────
void quais::switchToAddMode()
{
    currentRowId = -1;
    clearForm();

    ui->groupBox_ajout_q->setTitle("➕ Ajouter un Nouveau Quai");
    ui->groupBox_ajout_q->setStyleSheet("QGroupBox { border-left: 4px solid #27a860; }");

    ui->pushButton_ajouter_q->setVisible(true);
    ui->pushButton_modifier_q->setVisible(false);
    ui->pushButton_modifier_q->setEnabled(false);
    ui->pushButton_supprimer_q->setVisible(false);
    ui->pushButton_supprimer_q->setEnabled(false);
    ui->pushButton_annuler_q->setVisible(false);

    ui->tableWidget_quais->clearSelection();
}

void quais::switchToEditMode()
{
    ui->groupBox_ajout_q->setTitle("✏️ Modifier le Quai");
    ui->groupBox_ajout_q->setStyleSheet("QGroupBox { border-left: 4px solid #9b7535; }");

    ui->pushButton_ajouter_q->setVisible(false);
    ui->pushButton_modifier_q->setVisible(true);
    ui->pushButton_modifier_q->setEnabled(true);
    ui->pushButton_supprimer_q->setVisible(true);
    ui->pushButton_supprimer_q->setEnabled(true);
    ui->pushButton_annuler_q->setVisible(true);
}

// ─────────────────────────────────────────────────────────────────
//  onRowSelected  –  Fill the form from the selected row
// ─────────────────────────────────────────────────────────────────
void quais::onRowSelected()
{
    QList<QTableWidgetItem*> sel = ui->tableWidget_quais->selectedItems();
    if (sel.isEmpty()) return;

    int row = ui->tableWidget_quais->currentRow();
    if (row < 0) return;

    currentRowId = ui->tableWidget_quais->item(row, 0)->text().toInt();
    ui->lineEdit_numero->setText(ui->tableWidget_quais->item(row, 1)->text());
    ui->spinBox_capacite->setValue(ui->tableWidget_quais->item(row, 2)->text().toInt());
    ui->lineEdit_zone->setText(ui->tableWidget_quais->item(row, 3)->text());
    ui->comboBox_statut->setCurrentText(ui->tableWidget_quais->item(row, 4)->text());

    switchToEditMode();
}

// ─────────────────────────────────────────────────────────────────
//  CREATE  –  onAjouterClicked
// ─────────────────────────────────────────────────────────────────
void quais::onAjouterClicked()
{
    QString numero   = ui->lineEdit_numero->text().trimmed();
    int     capacite = ui->spinBox_capacite->value();
    QString zone     = ui->lineEdit_zone->text().trimmed();
    QString statut   = ui->comboBox_statut->currentText();

    if (numero.isEmpty() || zone.isEmpty()) {
        QMessageBox::warning(nullptr, "Champs manquants", "Numéro et Zone sont obligatoires.");
        return;
    }
    if (capacite <= 0) {
        QMessageBox::warning(nullptr, "Capacité invalide", "La capacité doit être supérieure à 0.");
        return;
    }

    // Unicité du numéro
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM Quais WHERE Nom = :num");
    chk.bindValue(":num", numero);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        QMessageBox::warning(nullptr, "Doublon", "Un quai avec ce numéro existe déjà.");
        return;
    }

    QSqlQuery q;
    q.prepare(
        "INSERT INTO Quais (ID_Quai, Nom, Capacite, Zone, Statut) "
        "VALUES (SEQ_QUAIS.NEXTVAL, :nom, :cap, :zone, :statut)"
    );
    q.bindValue(":nom",    numero);
    q.bindValue(":cap",    capacite);
    q.bindValue(":zone",   zone);
    q.bindValue(":statut", statut);

    if (!q.exec()) {
        QMessageBox::critical(nullptr, "Erreur INSERT",
                              "Impossible d'ajouter le quai :\n" + q.lastError().text());
        return;
    }

    // Récupérer l'ID généré
    QSqlQuery idQ;
    int newId = nextId++;
    if (idQ.exec("SELECT SEQ_QUAIS.CURRVAL FROM dual") && idQ.next())
        newId = idQ.value(0).toInt();

    int row = ui->tableWidget_quais->rowCount();
    ui->tableWidget_quais->insertRow(row);
    ui->tableWidget_quais->setItem(row, 0, new QTableWidgetItem(QString::number(newId)));
    ui->tableWidget_quais->setItem(row, 1, new QTableWidgetItem(numero));
    ui->tableWidget_quais->setItem(row, 2, new QTableWidgetItem(QString::number(capacite)));
    ui->tableWidget_quais->setItem(row, 3, new QTableWidgetItem(zone));
    ui->tableWidget_quais->setItem(row, 4, new QTableWidgetItem(statut));

    updateStatistics();
    switchToAddMode();
    QMessageBox::information(nullptr, "Succès",
                             QString("Quai « %1 » ajouté avec succès.").arg(numero));
}

// ─────────────────────────────────────────────────────────────────
//  UPDATE  –  onModifierClicked
// ─────────────────────────────────────────────────────────────────
void quais::onModifierClicked()
{
    if (currentRowId == -1) {
        QMessageBox::warning(nullptr, "Aucune sélection", "Veuillez sélectionner un quai dans la liste.");
        return;
    }

    QString numero   = ui->lineEdit_numero->text().trimmed();
    int     capacite = ui->spinBox_capacite->value();
    QString zone     = ui->lineEdit_zone->text().trimmed();
    QString statut   = ui->comboBox_statut->currentText();

    if (numero.isEmpty() || zone.isEmpty()) {
        QMessageBox::warning(nullptr, "Champs manquants", "Numéro et Zone sont obligatoires.");
        return;
    }
    if (capacite <= 0) {
        QMessageBox::warning(nullptr, "Capacité invalide", "La capacité doit être supérieure à 0.");
        return;
    }

    // Unicité (exclure le quai courant)
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM Quais WHERE Nom = :num AND ID_Quai <> :id");
    chk.bindValue(":num", numero);
    chk.bindValue(":id",  currentRowId);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        QMessageBox::warning(nullptr, "Doublon", "Un autre quai porte déjà ce numéro.");
        return;
    }

    QSqlQuery q;
    q.prepare(
        "UPDATE Quais SET Nom=:nom, Capacite=:cap, Zone=:zone, Statut=:statut "
        "WHERE ID_Quai=:id"
    );
    q.bindValue(":nom",    numero);
    q.bindValue(":cap",    capacite);
    q.bindValue(":zone",   zone);
    q.bindValue(":statut", statut);
    q.bindValue(":id",     currentRowId);

    if (!q.exec()) {
        QMessageBox::critical(nullptr, "Erreur UPDATE",
                              "Impossible de modifier le quai :\n" + q.lastError().text());
        return;
    }

    for (int r = 0; r < ui->tableWidget_quais->rowCount(); ++r) {
        if (ui->tableWidget_quais->item(r, 0)->text().toInt() == currentRowId) {
            ui->tableWidget_quais->item(r, 1)->setText(numero);
            ui->tableWidget_quais->item(r, 2)->setText(QString::number(capacite));
            ui->tableWidget_quais->item(r, 3)->setText(zone);
            ui->tableWidget_quais->item(r, 4)->setText(statut);
            break;
        }
    }

    updateStatistics();
    switchToAddMode();
    QMessageBox::information(nullptr, "Succès",
                             QString("Quai « %1 » modifié avec succès.").arg(numero));
}

// ─────────────────────────────────────────────────────────────────
//  DELETE  –  onSupprimerClicked
// ─────────────────────────────────────────────────────────────────
void quais::onSupprimerClicked()
{
    if (currentRowId == -1) {
        QMessageBox::warning(nullptr, "Aucune sélection", "Veuillez sélectionner un quai à supprimer.");
        return;
    }

    QString nomQuai;
    for (int r = 0; r < ui->tableWidget_quais->rowCount(); ++r) {
        if (ui->tableWidget_quais->item(r, 0)->text().toInt() == currentRowId) {
            nomQuai = ui->tableWidget_quais->item(r, 1)->text();
            break;
        }
    }

    // Vérifier les dépendances (Bateaux liés au quai)
    QSqlQuery depQ;
    depQ.prepare("SELECT COUNT(*) FROM Bateaux WHERE ID_Quais = :id");
    depQ.bindValue(":id", currentRowId);
    if (depQ.exec() && depQ.next() && depQ.value(0).toInt() > 0) {
        QMessageBox::warning(nullptr, "Suppression impossible",
                             "Ce quai est utilisé par des bateaux.\n"
                             "Veuillez d'abord désassocier ou supprimer les bateaux liés.");
        return;
    }

    auto rep = QMessageBox::question(
        nullptr, "Confirmer la suppression",
        QString("Supprimer définitivement le quai « %1 » ?\nCette action est irréversible.")
            .arg(nomQuai),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No
    );
    if (rep != QMessageBox::Yes) return;

    QSqlQuery q;
    q.prepare("DELETE FROM Quais WHERE ID_Quai = :id");
    q.bindValue(":id", currentRowId);

    if (!q.exec()) {
        QMessageBox::critical(nullptr, "Erreur DELETE",
                              "Impossible de supprimer le quai :\n" + q.lastError().text());
        return;
    }

    for (int r = 0; r < ui->tableWidget_quais->rowCount(); ++r) {
        if (ui->tableWidget_quais->item(r, 0)->text().toInt() == currentRowId) {
            ui->tableWidget_quais->removeRow(r);
            break;
        }
    }

    updateStatistics();
    switchToAddMode();
    QMessageBox::information(nullptr, "Supprimé",
                             QString("Quai « %1 » supprimé.").arg(nomQuai));
}

// ─────────────────────────────────────────────────────────────────
//  Annuler
// ─────────────────────────────────────────────────────────────────
void quais::onAnnulerClicked()
{
    switchToAddMode();
}

// ─────────────────────────────────────────────────────────────────
//  Recherche dynamique
// ─────────────────────────────────────────────────────────────────
void quais::onSearchChanged(const QString &text)
{
    QString filter = text.trimmed().toLower();
    for (int r = 0; r < ui->tableWidget_quais->rowCount(); ++r) {
        bool found = false;
        for (int c = 1; c <= 4; ++c) {
            if (ui->tableWidget_quais->item(r, c) &&
                ui->tableWidget_quais->item(r, c)->text().toLower().contains(filter)) {
                found = true;
                break;
            }
        }
        ui->tableWidget_quais->setRowHidden(r, !found);
    }
}

// ─────────────────────────────────────────────────────────────────
//  Export CSV  (opened with Excel)
// ─────────────────────────────────────────────────────────────────
void quais::onExportExcel()
{
    QString path = QFileDialog::getSaveFileName(
        nullptr, "Exporter les quais", "quais_export.csv",
        "Fichier CSV (*.csv);;Tous les fichiers (*)"
    );
    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(nullptr, "Erreur", "Impossible de créer le fichier :\n" + path);
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "ID;Numéro;Capacité (T);Zone;Statut\n";

    for (int r = 0; r < ui->tableWidget_quais->rowCount(); ++r) {
        if (ui->tableWidget_quais->isRowHidden(r)) continue;
        for (int c = 0; c < 5; ++c) {
            out << ui->tableWidget_quais->item(r, c)->text();
            if (c < 4) out << ";";
        }
        out << "\n";
    }
    file.close();

    QMessageBox::information(nullptr, "Export réussi",
                             QString("Fichier exporté avec succès :\n%1").arg(path));
}

// ─────────────────────────────────────────────────────────────────
//  Tri par Capacité (toggle asc/desc)
// ─────────────────────────────────────────────────────────────────
void quais::onSortByCapacite()
{
    int rowCount = ui->tableWidget_quais->rowCount();
    if (rowCount < 2) return;

    struct RowData { QStringList cells; };
    QVector<RowData> rows;
    rows.reserve(rowCount);

    for (int r = 0; r < rowCount; ++r) {
        RowData rd;
        for (int c = 0; c < 5; ++c)
            rd.cells << (ui->tableWidget_quais->item(r, c)
                             ? ui->tableWidget_quais->item(r, c)->text()
                             : "");
        rows.append(rd);
    }

    bool asc = sortAscending;
    std::sort(rows.begin(), rows.end(), [asc](const RowData &a, const RowData &b) {
        return asc ? a.cells[2].toInt() < b.cells[2].toInt()
                   : a.cells[2].toInt() > b.cells[2].toInt();
    });
    sortAscending = !sortAscending;

    for (int r = 0; r < rowCount; ++r)
        for (int c = 0; c < 5; ++c)
            ui->tableWidget_quais->item(r, c)->setText(rows[r].cells[c]);

    QString arrow = sortAscending ? "⬇ Trier par Capacité" : "⬆ Trier par Capacité";
    ui->pushButton_tri_capacite->setText(arrow);
}

// ─────────────────────────────────────────────────────────────────
//  QR Code & Météo
// ─────────────────────────────────────────────────────────────────

void quais::onQrCodeClicked()
{
    if (currentRowId == -1) {
        QMessageBox::warning(ui->page_quais, "Erreur", "Veuillez sélectionner un quai pour générer son QR Code.");
        return;
    }

    int row = ui->tableWidget_quais->currentRow();
    if (row < 0) return;

    QString id       = ui->tableWidget_quais->item(row, 0)->text();
    QString nom      = ui->tableWidget_quais->item(row, 1)->text();
    QString capacite = ui->tableWidget_quais->item(row, 2)->text();
    QString zone     = ui->tableWidget_quais->item(row, 3)->text();
    QString statut   = ui->tableWidget_quais->item(row, 4)->text();

    QString qrText = QString("QUAI INFO\nID: %1\nNom: %2\nCapacite: %3\nZone: %4\nStatut: %5")
                         .arg(id).arg(nom).arg(capacite).arg(zone).arg(statut);

    qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(qrText.toUtf8().constData(), qrcodegen::QrCode::Ecc::MEDIUM);

    int scale = 10;
    int size = qr.getSize();
    QImage image(size * scale, size * scale, QImage::Format_RGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setBrush(Qt::black);
    painter.setPen(Qt::NoPen);
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
            if (qr.getModule(x, y))
                painter.drawRect(x * scale, y * scale, scale, scale);
    painter.end();

    QMessageBox msgBox(ui->page_quais);
    msgBox.setWindowTitle("QR Code Quai " + nom);
    msgBox.setText("Scannez ce QR Code pour obtenir les details du quai :");
    msgBox.setIconPixmap(QPixmap::fromImage(image));
    msgBox.exec();
}

void quais::onMeteoClicked()
{
    QUrl url("http://api.open-meteo.com/v1/forecast?latitude=36.8476&longitude=11.0939&current_weather=true");
    networkManager->get(QNetworkRequest(url));
}

void quais::onMeteoReply(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject obj = doc.object();

        if (obj.contains("current_weather")) {
            QJsonObject weather = obj["current_weather"].toObject();
            double temp = weather["temperature"].toDouble();
            double wind = weather["windspeed"].toDouble();
            QMessageBox::information(ui->page_quais, "Meteo - Kelibia",
                                     QString("Temperature : %1 C\nVent : %2 km/h").arg(temp).arg(wind));
        } else {
            QMessageBox::warning(ui->page_quais, "Meteo", "Donnees meteo introuvables.");
        }
    } else {
        QMessageBox::critical(ui->page_quais, "Erreur API", "Impossible de recuperer la meteo :\n" + reply->errorString());
    }
    reply->deleteLater();
}
