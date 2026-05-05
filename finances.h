#ifndef FINANCES_H
#define FINANCES_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QGroupBox>
#include <QLabel>

// finances is no longer a top-level window.
// It lives inside page_finances of the employees QStackedWidget.
// Call setPage(ui->page_finances) right after construction so the class
// can locate its widgets via findChild and wire up its signals/slots.

class finances : public QWidget
{
    Q_OBJECT
public:
    explicit finances(QWidget *parent = nullptr);
    ~finances();

    // Must be called once, immediately after construction.
    // page  = ui->page_finances  (already inside the stacked widget)
    void setPage(QWidget *page);

    // Called by employees::showFinancesPage() to refresh on navigation.
    void loadTransactions();

private slots:
    void onTableSelectionChanged();
    void onEnregistrerClicked();
    void onSupprimerClicked();
    void onAnnulerClicked();
    void onSousTypeChanged(const QString &sousType);
    void onExporterExcelClicked();
    void onStatistiquesClicked();
    void onArchiverClicked();

private:
    enum class PanelMode { ADD, EDIT };

    PanelMode m_mode;
    int       m_currentEditingRow;
    int       m_currentEditingId;

    // ── Widget pointers (resolved in setPage via findChild) ───────────
    QTableWidget *m_tableTransactions;

    QPushButton  *m_btnAjouter;
    QPushButton  *m_btnSupprimer;
    QPushButton  *m_btnModifier;      // doubles as "Annuler" in edit mode
    QPushButton  *m_btnRenouveler;
    QPushButton  *m_btnExporterPdf;
    QPushButton  *m_btnStatistiques;
    QPushButton  *m_btnResetFiltres;
    QPushButton  *m_btnArchiver;

    QLineEdit    *m_editTitre;
    QLineEdit    *m_editMontant;
    QLineEdit    *m_editDescription;

    QDateEdit    *m_dateEdit;

    QComboBox    *m_comboType;
    QComboBox    *m_comboSousType;
    QComboBox    *m_comboStatut;
    QComboBox    *m_comboIdEntite;

    QGroupBox    *m_groupBoxAjout;

    QLabel       *m_labelTotalCount;
    QLabel       *m_labelRecettesValue;
    QLabel       *m_labelDepensesValue;
    QLabel       *m_labelBalanceValue;

    // ── Helpers ───────────────────────────────────────────────────────
    void switchToAddMode();
    void switchToEditMode(int row);
    void updatePanelStyle();
    void updateStats();
};

#endif // FINANCES_H
