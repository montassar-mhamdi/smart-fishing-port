// ================================================================
//  quais.h  –  Port Manager Pro – Gestion des Quais
//  Controller embedded in page_quais of the main QStackedWidget.
//  No longer a QMainWindow – operates as a QObject controller
//  that drives the widgets living inside page_quais.
// ================================================================
#ifndef QUAIS_H
#define QUAIS_H

#include <QObject>
#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>

// Forward-declare the generated UI class so we don't need the
// full employees UI header here.
namespace Ui { class employees; }

class quais : public QObject
{
    Q_OBJECT

public:
    // Pass the pointer to page_quais and the shared ui object so
    // the controller can wire up its own widgets without owning them.
    explicit quais(QWidget *page, Ui::employees *ui, QObject *parent = nullptr);
    ~quais();

    // Called by employees::showQuaisPage() every time the user
    // navigates to page_quais – refreshes data from the DB.
    void loadData();

private slots:
    // Modes formulaire
    void switchToAddMode();
    void switchToEditMode();
    void onRowSelected();

    // CRUD
    void onAjouterClicked();
    void onModifierClicked();
    void onSupprimerClicked();
    void onAnnulerClicked();

    // Fonctionnalités supplémentaires
    void onSearchChanged(const QString &text);
    void onExportExcel();
    void onSortByCapacite();
    void onQrCodeClicked();
    void onMeteoClicked();
    void onMeteoReply(QNetworkReply *reply);

private:
    Ui::employees *ui;        // shared UI object – NOT owned by this class
    int  currentRowId;
    int  nextId;
    bool sortAscending;

    void loadFromDB();
    void setupConnections();
    void updateStatistics();
    void updateDateLabel();
    void clearForm();

    QNetworkAccessManager *networkManager;
};

#endif // QUAIS_H
