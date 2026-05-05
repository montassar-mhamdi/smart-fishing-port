#ifndef ARDUINOSCENARIODIALOG_H
#define ARDUINOSCENARIODIALOG_H

#include <QDialog>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTextEdit>

class ArduinoScenarioDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ArduinoScenarioDialog(QWidget *parent = nullptr);
    ~ArduinoScenarioDialog();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onStartClicked();
    void onRefreshPorts();
    void onReadyRead();

private:
    void buildUi();
    void log(const QString &msg);
    void setStatus(const QString &text, const QString &color = "#555");
    void lookupRfid(const QString &uid);
    void queryAndDisplayName(int fishermanId);
    void sendToArduino(const QString &msg);

    // UI
    QComboBox   *m_portCombo;
    QPushButton *m_refreshBtn;
    QPushButton *m_startBtn;
    QLabel      *m_statusLabel;
    QLabel      *m_uidLabel;
    QLabel      *m_resultLabel;
    QTextEdit   *m_logEdit;

    // Serial
    QSerialPort *m_serial;
    QString      m_lineBuf;   // accumulates bytes until '\n'
};

#endif // ARDUINOSCENARIODIALOG_H
