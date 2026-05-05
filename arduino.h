#ifndef ARDUINO_H
#define ARDUINO_H

#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QDebug>
#include <QString>
#include <QByteArray>

#include <QObject>

class Arduino : public QObject
{
    Q_OBJECT
public:
    Arduino(QObject *parent = nullptr);
    ~Arduino();
    int connect_arduino();
    int close_arduino();
    int write_to_arduino(QByteArray d);
    QByteArray read_from_arduino();
    QSerialPort* getserial();
    QString getarduino_port_name();

    // ── Bateaux module compatibility ──
    void connectArduino() { connect_arduino(); }
    bool isConnected() const { return arduino_is_available; }
    QString readLine() { return QString(read_from_arduino()); } // or readAll if needed
    void sendCommand(const QString &cmd) { write_to_arduino(cmd.toUtf8()); }

private:
    QSerialPort *serial;
    static const quint16 arduino_uno_vendor_id = 9025;
    static const quint16 arduino_uno_produit_id = 67;
    QString arduino_port_name;
    bool arduino_is_available;
    QByteArray data;
};



#endif // ARDUINO_H

