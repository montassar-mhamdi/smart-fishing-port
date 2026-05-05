# Arduino Scenario — Complete Explanation

## Hardware Involved

| Component | Role |
|---|---|
| Arduino Uno | Microcontroller — the bridge between the physical world and the Qt app on the PC |
| MFRC522 | RFID reader — reads cards via the SPI protocol |
| 16×2 LCD (I2C) | Displays the result to the user |
| USB cable | Serial communication channel between Arduino and Qt app |

---

## Overview: The Two Demi-Scenarios

Every time a card is scanned, the system runs two half-scenarios sequentially:

```
[RFID card] → Arduino → USB Serial → Qt App → SQL DB
                                                  ↓
[LCD display] ← Arduino ← USB Serial ← Qt App ←──┘
```

- **Demi-Scenario 1 (Input):** card is scanned → Arduino reads the UID → sends it to Qt → Qt queries the database
- **Demi-Scenario 2 (Output):** Qt finds the fisherman's name → sends it back to Arduino → Arduino displays it on the LCD

---

## Demi-Scenario 1 — RFID Card → PC

### Arduino Sketch: Setup

```cpp
Serial.begin(9600);
SPI.begin();
rfid.PCD_Init();
```

- `Serial.begin(9600)` — opens USB serial communication at 9600 baud (bits per second). Both Arduino and Qt must use the same baud rate or they cannot understand each other.
- `SPI.begin()` — activates the SPI bus (pins 10, 11, 12, 13). The MFRC522 uses SPI to communicate with the Arduino.
- `rfid.PCD_Init()` — powers up and initialises the MFRC522 chip. PCD = **P**roximity **C**oupling **D**evice (the reader itself).

```cpp
lcd.init();
lcd.backlight();
lcd.setCursor(0, 0);
lcd.print("Scan your card");
```

- `lcd.init()` — initialises the I2C LCD driver.
- `lcd.backlight()` — turns on the LCD backlight.
- `lcd.setCursor(0, 0)` — moves the cursor to column 0, row 0 (top-left corner).
- `lcd.print(...)` — writes text starting from the cursor position. At startup the screen shows **"Scan your card"**.

---

### Arduino Sketch: Main Loop — Detecting a Card

```cpp
if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;
```

- Called on every loop iteration (thousands of times per second).
- `PICC_IsNewCardPresent()` — checks whether a card is close enough to the antenna. PICC = **P**roximity **I**nductive **C**oupling **C**ard (the card itself).
- `PICC_ReadCardSerial()` — if a card is present, reads its serial data (UID).
- If either check fails → `return` skips the rest of the loop and tries again immediately.

---

### Arduino Sketch: Building the UID String

```cpp
String uid = "";
for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += ":";
}
uid.toUpperCase();
```

- `rfid.uid.uidByte` is a raw byte array, e.g. `[0xA3, 0x4F, 0x2B, 0x11]`.
- The loop converts each byte to 2-digit hexadecimal and joins them with `:` → `A3:4F:2B:11`.
- `if (uidByte[i] < 0x10) uid += "0"` — adds a leading zero for single-digit hex values (e.g. `0x05` → `"05"` not `"5"`), keeping the format consistent.
- `uid.toUpperCase()` — makes the UID uppercase so it always matches what is stored in the database.

---

### Arduino Sketch: Sending the UID to Qt

```cpp
Serial.println("RFID:" + uid);
```

- Sends the string `RFID:A3:4F:2B:11` followed by `\n` over USB serial to the Qt app.
- Qt reads this line and knows a card was scanned.

```cpp
rfid.PICC_HaltA();
rfid.PCD_StopCrypto1();
delay(2000);
```

- `PICC_HaltA()` — tells the card to stop responding so it is not read twice.
- `PCD_StopCrypto1()` — stops the encryption engine inside the MFRC522.
- `delay(2000)` — waits 2 seconds before the loop continues, preventing the same card from being read again immediately (debounce).

---

### Qt Side: Receiving the UID — `onReadyRead()`

This function is connected to `QSerialPort::readyRead`, which Qt fires automatically every time new bytes arrive on the serial port.

```cpp
m_lineBuf += QString::fromUtf8(m_serial->readAll());
```

- `readAll()` reads all bytes currently available in the serial buffer.
- They are appended to `m_lineBuf` because serial data can arrive in fragments — a full line may not arrive in one chunk.

```cpp
while (m_lineBuf.contains('\n')) {
    int idx      = m_lineBuf.indexOf('\n');
    QString line = m_lineBuf.left(idx).trimmed();
    m_lineBuf    = m_lineBuf.mid(idx + 1);
    if (line.isEmpty()) continue;
```

- Processes complete lines one by one.
- `indexOf('\n')` finds the first newline.
- `.left(idx)` extracts everything before it → the complete line.
- `.mid(idx + 1)` removes that line from the buffer so the next iteration processes the next line.
- `.trimmed()` removes stray `\r` characters (Windows line endings) or spaces.

```cpp
    if (line.startsWith("RFID:")) {
        QString uid = line.mid(5).trimmed().toUpper();
        m_uidLabel->setText(uid);
        lookupRfid(uid);
    }
```

- `startsWith("RFID:")` — checks the message type. The protocol could carry other messages, so this ensures only RFID lines are handled here.
- `line.mid(5)` — skips the first 5 characters (`RFID:`) and extracts only the UID value.
- Displays the UID in the dialog UI and calls the database lookup.

---

### Qt Side: First SQL Query — `lookupRfid(uid)`

```cpp
QSqlQuery q;
q.prepare("SELECT id FROM pecheurs WHERE rfid_uid = :uid");
q.bindValue(":uid", uid);
q.exec();
```

- **Table:** `pecheurs` (fishermen).
- **Goal:** find which fisherman owns the scanned card.
- `rfid_uid` is a column that stores the card UID assigned to each fisherman (set in advance by an administrator).
- `:uid` is a **named parameter** — `bindValue` replaces it with the actual UID at runtime. This prevents SQL injection attacks (no string concatenation with user data).
- `q.exec()` sends the query to the database.

```cpp
if (q.next()) {
    queryAndDisplayName(q.value(0).toInt());
} else {
    sendToArduino("NAME:UNKNOWN");
}
```

- `q.next()` moves to the first result row. Returns `true` if a row was found.
- `q.value(0).toInt()` reads the first column of that row (`id`) and converts it to an integer.
- **If found** → pass the `id` to `queryAndDisplayName` to get the full name.
- **If not found** → this card is not registered → send `NAME:UNKNOWN\n` to Arduino → LCD shows "Access denied".

---

## Demi-Scenario 2 — PC → LCD Display

### Qt Side: Second SQL Query — `queryAndDisplayName(fishermanId)`

```cpp
QSqlQuery q;
q.prepare("SELECT nom, prenom FROM pecheurs WHERE id = :id");
q.bindValue(":id", fishermanId);
q.exec();
```

- **Goal:** fetch the first name (`prenom`) and last name (`nom`) of the identified fisherman.
- Uses the `id` returned by the first query — two separate queries instead of one JOIN keeps the logic clear and each function single-purpose.

```cpp
QString name = q.value("prenom").toString() + " " +
               q.value("nom").toString().toUpper();
if (name.length() > 16)
    name = name.left(16);
```

- Builds the display name: `Ali BEN SALEM`.
- Last name in uppercase for readability on the LCD.
- Truncated to **16 characters** — the LCD is 16 columns wide. Any longer and the text would be cut off or overflow.

```cpp
sendToArduino("NAME:" + name);
```

---

### Qt Side: Sending to Arduino — `sendToArduino(msg)`

```cpp
m_serial->write((msg + "\n").toUtf8());
```

- Sends `NAME:Ali BEN SALEM\n` over the USB serial port.
- `+ "\n"` — the newline is the line terminator. The Arduino sketch reads characters until it sees `\n`, so without it the Arduino would wait forever.
- `.toUtf8()` converts the Qt `QString` (which is Unicode internally) to raw UTF-8 bytes for the serial wire.

---

### Arduino Sketch: Receiving and Displaying the Name

```cpp
while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
        inputBuffer.trim();
        if (inputBuffer.startsWith("NAME:")) {
            String name = inputBuffer.substring(5);
```

- `Serial.available()` — returns the number of bytes waiting in the serial receive buffer. `while` keeps reading as long as there is data.
- `Serial.read()` — reads one byte at a time into `c`.
- Characters accumulate in `inputBuffer` until `\n` arrives — same line-buffering technique as Qt uses.
- `inputBuffer.trim()` — removes `\r` or spaces.
- `inputBuffer.startsWith("NAME:")` — only react to NAME messages (the Arduino could receive other message types in future).
- `substring(5)` — skips `NAME:` and takes only the name.

```cpp
            lcd.clear();
            if (name == "UNKNOWN" || name == "DB_ERROR") {
                lcd.setCursor(0, 0);
                lcd.print("Access denied");
            } else {
                lcd.setCursor(0, 0);
                lcd.print("Welcome:");
                lcd.setCursor(0, 1);
                lcd.print(name);
            }
            delay(3000);
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Scan your card");
```

- `lcd.clear()` — erases all 32 characters on screen.
- `lcd.setCursor(col, row)` — positions the cursor. `(0,0)` = top-left, `(0,1)` = bottom-left.
- If the name is `UNKNOWN` or `DB_ERROR` → top line shows **"Access denied"**.
- Otherwise → top line: **"Welcome:"** / bottom line: **fisherman's name**.
- `delay(3000)` — holds the message for 3 seconds.
- After the delay the screen resets to **"Scan your card"**, ready for the next person.

---

## Complete Message Flow Summary

```
1. Card tapped on MFRC522
2. Arduino reads UID bytes → builds "A3:4F:2B:11"
3. Arduino sends:   RFID:A3:4F:2B:11\n       (USB serial → Qt)
4. Qt onReadyRead() receives the line
5. Qt SQL query 1:  SELECT id FROM pecheurs WHERE rfid_uid = 'A3:4F:2B:11'
6. Qt SQL query 2:  SELECT nom, prenom FROM pecheurs WHERE id = 95
7. Qt builds name:  "Ali BEN SALEM" (truncated to 16 chars)
8. Qt sends:        NAME:Ali BEN SALEM\n      (Qt → USB serial → Arduino)
9. Arduino receives the line, clears LCD
10. LCD line 1: "Welcome:"   LCD line 2: "Ali BEN SALEM"
11. After 3 seconds → LCD resets to "Scan your card"
```

---

## Serial Protocol Reference

| Direction | Message format | Meaning |
|---|---|---|
| Arduino → Qt | `RFID:A3:4F:2B:11\n` | Card scanned, UID follows |
| Qt → Arduino | `NAME:Ali BEN SALEM\n` | Fisherman found, display name |
| Qt → Arduino | `NAME:UNKNOWN\n` | UID not in database |
| Qt → Arduino | `NAME:DB_ERROR\n` | Database query failed |

**Baud rate:** 9600 — both sides must match or data is garbled.  
**Line ending:** `\n` — marks the end of every message.

---

## Database Schema (relevant columns)

```sql
-- pecheurs table
id          INT PRIMARY KEY
nom         VARCHAR      -- last name
prenom      VARCHAR      -- first name
rfid_uid    VARCHAR(20)  -- e.g. 'A3:4F:2B:11', assigned to one card
statut      VARCHAR      -- 'Inactif' / 'En mer'
```

To register a card to a fisherman:
```sql
UPDATE pecheurs SET rfid_uid = 'A3:4F:2B:11' WHERE id = 1;
COMMIT;
```

The UID must be **uppercase with colons** exactly as the Arduino prints it, otherwise `WHERE rfid_uid = :uid` will never match.
