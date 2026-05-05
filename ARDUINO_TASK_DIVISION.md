# Arduino Scenario — Task Division (Who Did What)

## How We Split the Work

The scenario has two halves that run sequentially every time a card is scanned:

```
[RFID card tap]
      │
      ▼
  PERSON 1 — Arduino side
  Reads the card UID, sends it over USB serial
      │
      ▼  RFID:A3:4F:2B:11\n
      │
  PERSON 2 — Qt/PC side
  Receives UID → queries DB → resolves name
      │
      ▼  NAME:Ali BEN SALEM\n
      │
  PERSON 1 — Arduino side again
  Receives the name, displays it on the LCD
```

The two halves communicate exclusively through plain text lines over the USB serial cable.
The contract between us: **one sends `RFID:`, the other answers `NAME:`**.

---

---

# PERSON 1 — Arduino Side

## Responsibilities

- Writing the Arduino sketch (`.ino` file)
- Wiring the MFRC522 RFID reader to the Arduino
- Wiring the 16×2 LCD to the Arduino
- Reading the card UID from the MFRC522
- Formatting the UID and sending it to the PC over serial
- Receiving the `NAME:` response from the Qt app
- Displaying the fisherman's name (or "Access denied") on the LCD

---

## Hardware Wiring

### MFRC522 RFID Reader → Arduino Uno

| MFRC522 pin | Arduino pin | Notes |
|---|---|---|
| SDA (SS) | **10** | Chip select |
| SCK | **13** | SPI clock |
| MOSI | **11** | SPI data out |
| MISO | **12** | SPI data in |
| RST | **9** | Reset |
| GND | **GND** | |
| 3.3V | **3.3V** | ⚠️ NEVER connect to 5V |

### LCD 16×2 with I2C adapter → Arduino Uno

| LCD I2C pin | Arduino pin |
|---|---|
| SDA | **A4** |
| SCL | **A5** |
| VCC | **5V** |
| GND | **GND** |

---

## Libraries to Install

Open Arduino IDE → Sketch → Include Library → Manage Libraries:

| Library | Author | Used for |
|---|---|---|
| **MFRC522** | GithubCommunity | RFID reader |
| **LiquidCrystal_I2C** | Frank de Brabander | I2C LCD |

---

## The Arduino Sketch (Full Code)

```cpp
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN  10
#define RST_PIN  9

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // change 0x27 to 0x3F if screen stays blank

String inputBuffer = "";

void setup() {
    Serial.begin(9600);   // must match Qt side — both use 9600
    SPI.begin();
    rfid.PCD_Init();

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Scan your card");
}

void loop() {
    // ── 1. Check for incoming NAME: response from Qt ──────────────────────
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n') {
            inputBuffer.trim();
            if (inputBuffer.startsWith("NAME:")) {
                String name = inputBuffer.substring(5);  // strip "NAME:"
                lcd.clear();
                if (name == "UNKNOWN" || name == "DB_ERROR") {
                    lcd.setCursor(0, 0);
                    lcd.print("Access denied");
                } else {
                    lcd.setCursor(0, 0);
                    lcd.print("Welcome:");
                    lcd.setCursor(0, 1);
                    lcd.print(name);  // max 16 chars — Qt already truncated it
                }
                delay(3000);
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Scan your card");
            }
            inputBuffer = "";
        } else {
            inputBuffer += c;
        }
    }

    // ── 2. Scan for a new RFID card ───────────────────────────────────────
    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
        return;

    // Build UID string: raw bytes [0xA3, 0x4F, 0x2B, 0x11] → "A3:4F:2B:11"
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
        if (rfid.uid.uidByte[i] < 0x10) uid += "0";   // leading zero for e.g. 0x05 → "05"
        uid += String(rfid.uid.uidByte[i], HEX);
        if (i < rfid.uid.size - 1) uid += ":";
    }
    uid.toUpperCase();   // must match DB storage: "A3:4F:2B:11" not "a3:4f:2b:11"

    // Show UID on LCD while Qt processes
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Card detected");
    lcd.setCursor(0, 1);
    lcd.print(uid);

    // ── 3. Send UID to Qt app ─────────────────────────────────────────────
    Serial.println("RFID:" + uid);   // Qt receives: "RFID:A3:4F:2B:11\n"

    rfid.PICC_HaltA();         // stop card from responding again
    rfid.PCD_StopCry	pto1();    // reset MFRC522 encryption engine
    delay(2000);               // debounce — prevents double-reading same card
}
```

---

## Code Walkthrough — Step by Step

### Setup

```cpp
Serial.begin(9600);
```
Opens USB serial communication at 9600 baud. **Both Arduino and Qt must use the exact same baud rate** or all data is garbled.

```cpp
SPI.begin();
rfid.PCD_Init();
```
Activates the SPI bus (the hardware protocol the MFRC522 uses to talk to the Arduino: pins 10, 11, 12, 13) and powers up the RFID reader chip.

```cpp
lcd.init();
lcd.backlight();
lcd.setCursor(0, 0);
lcd.print("Scan your card");
```
Starts the I2C LCD, turns on the backlight, and shows the idle message on the top line.

---

### Reading the Card

```cpp
if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;
```
Called thousands of times per second. `PICC_IsNewCardPresent()` checks if a card is near the antenna. `PICC_ReadCardSerial()` reads its UID. If either fails → skip and loop again.

---

### Building the UID String

```cpp
for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += ":";
}
uid.toUpperCase();
```
`rfid.uid.uidByte` is a raw byte array: `[0xA3, 0x4F, 0x2B, 0x11]`.  
The loop converts each byte to 2-digit hex and joins with `:` → `A3:4F:2B:11`.  
The leading-zero check ensures `0x05` becomes `"05"` not `"5"`.  
`toUpperCase()` guarantees the UID matches what is stored in the database.

---

### Sending to Qt

```cpp
Serial.println("RFID:" + uid);
```
Sends `RFID:A3:4F:2B:11\n` over USB to the Qt app. Qt reads this line, strips `RFID:`, and queries the database.

---

### Receiving the Name and Displaying It

```cpp
while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') { ... }
    else { inputBuffer += c; }
}
```
Characters accumulate one by one into `inputBuffer` until `\n` arrives — same line-buffering technique Qt uses on its side.

```cpp
String name = inputBuffer.substring(5);  // strip "NAME:"
lcd.clear();
if (name == "UNKNOWN" || name == "DB_ERROR") {
    lcd.print("Access denied");
} else {
    lcd.setCursor(0, 0); lcd.print("Welcome:");
    lcd.setCursor(0, 1); lcd.print(name);
}
```
- `UNKNOWN` → card not in the database → **"Access denied"** on the LCD.
- `DB_ERROR` → something broke on the Qt/DB side → same message.
- Any real name → **"Welcome:"** on line 1, the name on line 2.

After 3 seconds the LCD resets to `"Scan your card"` for the next person.

---

---

# PERSON 2 — Qt/PC Side

## Responsibilities

- Building the dialog UI (`ArduinoScenarioDialog`)
- Opening and managing the serial port connection
- Receiving and parsing incoming `RFID:` lines from Arduino
- Running SQL queries against the `pecheurs` table
- Sending the fisherman's name back as a `NAME:` line
- Displaying the result visually in the Qt dialog

---

## Files

| File | Role |
|---|---|
| `arduinoscenariodialog.h` | Class declaration |
| `arduinoscenariodialog.cpp` | Full implementation |

---

## Full Qt Code

### `arduinoscenariodialog.h`

```cpp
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

    QComboBox   *m_portCombo;
    QPushButton *m_refreshBtn;
    QPushButton *m_startBtn;
    QLabel      *m_statusLabel;
    QLabel      *m_uidLabel;
    QLabel      *m_resultLabel;
    QTextEdit   *m_logEdit;

    QSerialPort *m_serial;
    QString      m_lineBuf;   // accumulates bytes until '\n'
};

#endif
```

---

### `arduinoscenariodialog.cpp` — Serial Connection

```cpp
// Constructor: create the serial port object and connect its readyRead signal
ArduinoScenarioDialog::ArduinoScenarioDialog(QWidget *parent)
    : QDialog(parent), m_serial(nullptr)
{
    setWindowTitle("Arduino Scenario — RFID Access");
    setMinimumSize(480, 420);
    buildUi();
    m_serial = new QSerialPort(this);
    connect(m_serial, &QSerialPort::readyRead, this, &ArduinoScenarioDialog::onReadyRead);
    onRefreshPorts();
}
```

```cpp
// Refresh available COM ports into the dropdown
void ArduinoScenarioDialog::onRefreshPorts()
{
    m_portCombo->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : ports) {
        QString label = info.portName();
        if (!info.description().isEmpty())
            label += "  (" + info.description() + ")";
        m_portCombo->addItem(label, info.portName());
    }
}
```

```cpp
// Connect / Disconnect toggle
void ArduinoScenarioDialog::onStartClicked()
{
    if (m_serial->isOpen()) {
        m_serial->close();
        setStatus("Disconnected", "#555");
        return;
    }

    QString portName = m_portCombo->currentData().toString();
    m_serial->setPortName(portName);
    m_serial->setBaudRate(QSerialPort::Baud9600);   // must match Arduino sketch
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    if (!m_serial->open(QIODevice::ReadWrite)) {
        QMessageBox::critical(this, "Serial Error", m_serial->errorString());
        return;
    }
    setStatus("Waiting for RFID scan…", "#1565C0");
}
```

---

### `arduinoscenariodialog.cpp` — Receiving the UID

```cpp
void ArduinoScenarioDialog::onReadyRead()
{
    // Append whatever bytes arrived to our buffer
    m_lineBuf += QString::fromUtf8(m_serial->readAll());

    // Process complete lines one by one
    while (m_lineBuf.contains('\n')) {
        int idx      = m_lineBuf.indexOf('\n');
        QString line = m_lineBuf.left(idx).trimmed();   // extract the line
        m_lineBuf    = m_lineBuf.mid(idx + 1);          // remove it from buffer

        if (line.isEmpty()) continue;
        log("← Arduino: " + line);

        if (line.startsWith("RFID:")) {
            QString uid = line.mid(5).trimmed().toUpper();  // strip "RFID:"
            m_uidLabel->setText(uid);
            lookupRfid(uid);
        }
    }
}
```

**Why buffer?** Serial data can arrive in fragments. `readAll()` might return only half a line. We accumulate everything and only process when we see a `\n`.

---

### `arduinoscenariodialog.cpp` — First SQL Query

```cpp
void ArduinoScenarioDialog::lookupRfid(const QString &uid)
{
    setStatus("Looking up UID: " + uid + " …", "#E65100");

    QSqlQuery q;
    q.prepare("SELECT id FROM pecheurs WHERE rfid_uid = :uid");
    q.bindValue(":uid", uid);   // named parameter — prevents SQL injection

    if (!q.exec()) {
        log("DB error: " + q.lastError().text());
        sendToArduino("NAME:DB_ERROR");
        return;
    }

    if (q.next()) {
        // Card found → fetch the fisherman's full name
        queryAndDisplayName(q.value(0).toInt());
    } else {
        // Card not registered
        log("UID not registered: " + uid);
        m_resultLabel->setText("Unknown card");
        sendToArduino("NAME:UNKNOWN");
    }
}
```

Query: `SELECT id FROM pecheurs WHERE rfid_uid = 'A3:4F:2B:11'`  
The `rfid_uid` column was added to the `pecheurs` table and populated in advance by an admin.

---

### `arduinoscenariodialog.cpp` — Second SQL Query + Name Truncation

```cpp
void ArduinoScenarioDialog::queryAndDisplayName(int fishermanId)
{
    QSqlQuery q;
    q.prepare("SELECT nom, prenom FROM pecheurs WHERE id = :id");
    q.bindValue(":id", fishermanId);

    if (!q.exec() || !q.next()) {
        sendToArduino("NAME:UNKNOWN_ID");
        return;
    }

    QString name = q.value("prenom").toString() + " " +
                   q.value("nom").toString().toUpper();

    // LCD is 16 columns wide — truncate to fit
    if (name.length() > 16)
        name = name.left(16);

    // Update the dialog UI
    m_resultLabel->setText(name);
    m_resultLabel->setStyleSheet(
        "font-size:26px; font-weight:bold; color:#2E7D32; padding:18px;"
        "background:#E8F5E9; border-radius:8px; border:2px solid #66BB6A;");
    setStatus("Access granted → " + name, "#2E7D32");

    // Send the name to Arduino for the LCD
    sendToArduino("NAME:" + name);
}
```

---

### `arduinoscenariodialog.cpp` — Sending Back to Arduino

```cpp
void ArduinoScenarioDialog::sendToArduino(const QString &msg)
{
    if (m_serial && m_serial->isOpen()) {
        m_serial->write((msg + "\n").toUtf8());   // append \n — Arduino reads until \n
        log("→ Arduino: " + msg);
    }
}
```

`+ "\n"` is critical: the Arduino sketch reads characters one by one until it sees `\n`. Without it, the Arduino would wait forever and never process the message.  
`.toUtf8()` converts Qt's internal Unicode string to raw bytes for the serial wire.

---

### Clean Close

```cpp
void ArduinoScenarioDialog::closeEvent(QCloseEvent *event)
{
    if (m_serial && m_serial->isOpen())
        m_serial->close();   // always release the COM port on exit
    event->accept();
}
```

---

## Database Setup (Person 2's responsibility)

```sql
-- Add the RFID column (run once)
ALTER TABLE pecheurs ADD rfid_uid VARCHAR(20);

-- Assign a card to a fisherman
UPDATE pecheurs SET rfid_uid = 'A3:4F:2B:11' WHERE id = 1;
COMMIT;
```

The UID must be **uppercase with colons** exactly as the Arduino prints it, or the `WHERE rfid_uid = :uid` query will never match.

---

---

# The Full Flow Together

```
1.  Card tapped on MFRC522
2.  Arduino reads raw UID bytes → formats as "A3:4F:2B:11"
3.  Arduino sends:   RFID:A3:4F:2B:11\n          (USB serial → Qt)
4.  Qt onReadyRead() receives bytes into m_lineBuf
5.  Qt extracts line, strips "RFID:", calls lookupRfid()
6.  Qt SQL query 1:  SELECT id FROM pecheurs WHERE rfid_uid = 'A3:4F:2B:11'
7.  Qt SQL query 2:  SELECT nom, prenom FROM pecheurs WHERE id = 95
8.  Qt builds name:  "Ali BEN SALEM" (truncated to 16 chars)
9.  Qt sends:        NAME:Ali BEN SALEM\n          (Qt → USB serial → Arduino)
10. Arduino receives line, strips "NAME:"
11. LCD line 1: "Welcome:"     LCD line 2: "Ali BEN SALEM"
12. After 3 seconds → LCD resets to "Scan your card"
```

---

# Serial Protocol Reference

| Direction | Message | Meaning |
|---|---|---|
| Arduino → Qt | `RFID:A3:4F:2B:11\n` | Card scanned, UID follows |
| Qt → Arduino | `NAME:Ali BEN SALEM\n` | Fisherman found, display name |
| Qt → Arduino | `NAME:UNKNOWN\n` | UID not in database |
| Qt → Arduino | `NAME:DB_ERROR\n` | Database query failed |

**Baud rate:** 9600 on both sides.  
**Line ending:** `\n` terminates every message.  
**Format:** plain UTF-8 text — no binary, no headers.
