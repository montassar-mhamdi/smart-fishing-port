#include "arduino.h"

Arduino::Arduino(QObject *parent) : QObject(parent)
{
    data = "";
    arduino_port_name = "";
    arduino_is_available = false;
    serial = new QSerialPort;
}

Arduino::~Arduino()
{
    if (serial->isOpen()) {
        serial->close();
    }
    delete serial;
}

QString Arduino::getarduino_port_name()
{
    return arduino_port_name;
}

QSerialPort* Arduino::getserial()
{
    return serial;
}

int Arduino::connect_arduino()
{
    foreach (const QSerialPortInfo &serial_port_info, QSerialPortInfo::availablePorts()) {
        if (serial_port_info.hasVendorIdentifier() && serial_port_info.hasProductIdentifier()) {
            if (serial_port_info.vendorIdentifier() == arduino_uno_vendor_id &&
                serial_port_info.productIdentifier() == arduino_uno_produit_id) {
                arduino_is_available = true;
                arduino_port_name = serial_port_info.portName();
                qDebug() << "Arduino Officiel détecté:" << arduino_port_name;
                break;
            }
        }

        QString desc = serial_port_info.description().toLower();
        QString mfg = serial_port_info.manufacturer().toLower();
        if (desc.contains("arduino") || mfg.contains("arduino") ||
            desc.contains("ch340") || mfg.contains("wch") ||
            desc.contains("cp210") || mfg.contains("silicon labs") ||
            desc.contains("usb-serial")) {
            arduino_is_available = true;
            arduino_port_name = serial_port_info.portName();
            qDebug() << "Clone Arduino détecté:" << arduino_port_name;
            break;
        }
    }

    if (!arduino_is_available) {
        foreach (const QSerialPortInfo &serial_port_info, QSerialPortInfo::availablePorts()) {
            arduino_is_available = true;
            arduino_port_name = serial_port_info.portName();
            qDebug() << "Arduino non trouvé. Port par défaut:" << arduino_port_name;
            break;
        }
    }

    if (arduino_is_available) {
        serial->setPortName(arduino_port_name);
        if (serial->open(QSerialPort::ReadWrite)) {
            serial->setBaudRate(QSerialPort::Baud9600);
            serial->setDataBits(QSerialPort::Data8);
            serial->setParity(QSerialPort::NoParity);
            serial->setStopBits(QSerialPort::OneStop);
            serial->setFlowControl(QSerialPort::NoFlowControl);
            return 0;
        }
        return 1;
    }
    return -1;
}

int Arduino::close_arduino()
{
    if (serial->isOpen()) {
        serial->close();
        return 0;
    }
    return 1;
}

QByteArray Arduino::read_from_arduino()
{
    if (serial->isReadable()) {
        data = serial->readAll();
        return data;
    }
    return QByteArray();
}

int Arduino::write_to_arduino(QByteArray d)
{
    if (serial->isWritable()) {
        serial->write(d);
        return 0;
    } else {
        qDebug() << "Couldn't write to serial!";
        return 1;
    }
}
