# Arduino RFID Scenario — Full Documentation

## Overview

The Arduino scenario is triggered from the **Gestion Pêcheurs** page inside the Qt desktop app.  
It is split into two half-scenarios that run sequentially every time a card is scanned:

---

## The Two Demi-Scenarios

### Demi-Scenario 1 — RFID Authentication (Input)

**Hardware involved:** MFRC522 RFID reader + Arduino Uno + PC (USB serial)

**What happens:**
1. The Arduino waits for an RFID card to come close to the reader.
2. When a card is detected, the Arduino reads its **UID** (unique identifier burned into the card).
3. The Arduino formats the UID as `A3:4F:2B:11` and sends the line `RFID:A3:4F:2B:11\n` over USB serial to the PC.
4. The Qt app receives this line, extracts the UID, and queries the database:
   ```sql
   SELECT id FROM pecheurs WHERE rfid_uid = 'A3:4F:2B:11'
   ```
5. **If found** → the app fetches the fisherman's full name and proceeds to Demi-Scenario 2.
6. **If not found** → the app sends `NAME:UNKNOWN\n` back to Arduino and displays "Unknown card" in the dialog.

**Input:** physical RFID card tap  
**Output of this half:** fisherman identity resolved (or rejected)

---

### Demi-Scenario 2 — LCD Display (Output)

**Hardware involved:** Arduino Uno + 16×2 LCD

**What happens:**
1. After the Qt app resolves the identity it sends `NAME:<firstname> <LASTNAME>\n` over serial back to the Arduino.
   - The name is truncated to **16 characters maximum** to fit one LCD line.
   - Examples: `NAME:Ali BEN SALEM`, `NAME:UNKNOWN`, `NAME:DB_ERROR`
2. The Arduino receives this line and writes it to the LCD:
   - Line 1: `Welcome:`
   - Line 2: the fisherman's name
   - If `UNKNOWN` or `DB_ERROR`: Line 1 shows `Access denied`
3. The LCD holds the message until the next card scan resets it.

**Input:** `NAME:<name>\n` string over serial  
**Output:** text printed on the 16×2 LCD screen

---

## Hardware Required

| Component | Quantity |
|---|---|
| Arduino Uno (or Mega) | 1 |
| MFRC522 RFID reader module | 1 |
| RFID card or key fob (13.56 MHz) | 1+ |
| 16×2 LCD display | 1 |
| USB cable (Arduino ↔ PC) | 1 |
| Jumper wires | ~20 |
| 220Ω resistor (parallel LCD only) | 1 |
| 10kΩ potentiometer (parallel LCD only) | 1 |

---

## Wiring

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
| IRQ | not connected | unused |

> **Critical:** The MFRC522 is a 3.3V module. Connecting VCC to 5V will permanently damage it.

---

### LCD 16×2 — Option A: I2C LCD (recommended — only 4 wires)

Recognizable by the small blue PCF8574 adapter board soldered on the back.

| LCD I2C pin | Arduino pin |
|---|---|
| SDA | **A4** |
| SCL | **A5** |
| VCC | **5V** |
| GND | **GND** |

Default I2C address is usually `0x27`. If the LCD does not turn on, try `0x3F`.

---

### LCD 16×2 — Option B: Parallel LCD (16 pins, no adapter board)

| LCD pin | Name | Arduino pin |
|---|---|---|
| 1 | VSS | GND |
| 2 | VDD | 5V |
| 3 | V0 (contrast) | Potentiometer middle pin |
| 4 | RS | **2** |
| 5 | RW | GND |
| 6 | E | **3** |
| 7–10 | D0–D3 | not connected |
| 11 | D4 | **4** |
| 12 | D5 | **5** |
| 13 | D6 | **6** |
| 14 | D7 | **7** |
| 15 | A (backlight +) | 5V via 220Ω resistor |
| 16 | K (backlight −) | GND |

Potentiometer: left pin → 5V, right pin → GND, middle pin → LCD pin 3.

---

## Arduino Libraries to Install

Open Arduino IDE → Sketch → Include Library → Manage Libraries, then install:

| Library | Author | Used for |
|---|---|---|
| **MFRC522** | GithubCommunity | RFID reader |
| **LiquidCrystal_I2C** | Frank de Brabander | I2C LCD (Option A only) |

The `LiquidCrystal` library (parallel LCD) and `SPI` library are built into Arduino IDE — no install needed.

---

## Arduino Sketch

### Version A — I2C LCD

```cpp
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN  10
#define RST_PIN  9

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // change 0x27 to 0x3F if blank screen

String inputBuffer = "";

void setup() {
    Serial.begin(9600);
    SPI.begin();
    rfid.PCD_Init();

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Scan your card");
}

void loop() {
    // ── Receive NAME: response from Qt app ───────────────────────────────
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n') {
            inputBuffer.trim();
            if (inputBuffer.startsWith("NAME:")) {
                String name = inputBuffer.substring(5);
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
            }
            inputBuffer = "";
        } else {
            inputBuffer += c;
        }
    }

    // ── Scan RFID card ───────────────────────────────────────────────────
    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
        return;

    // Build UID string: "A3:4F:2B:11"
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
        if (rfid.uid.uidByte[i] < 0x10) uid += "0";
        uid += String(rfid.uid.uidByte[i], HEX);
        if (i < rfid.uid.size - 1) uid += ":";
    }
    uid.toUpperCase();

    // Show UID on LCD while waiting for response
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Card detected");
    lcd.setCursor(0, 1);
    lcd.print(uid);

    // Send to Qt app
    Serial.println("RFID:" + uid);

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

    delay(2000);  // debounce — prevents reading the same card twice
}
```

---

### Version B — Parallel LCD

Same as Version A but replace the LCD lines:

```cpp
// Replace includes:
#include <LiquidCrystal.h>

// Replace object:
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);  // RS, E, D4, D5, D6, D7

// Replace setup LCD lines:
lcd.begin(16, 2);

// All lcd.print() / lcd.setCursor() / lcd.clear() calls stay identical.
```

---

## Qt Application Side

### How to open the dialog

In the app: **Gestion Pêcheurs** page → click the **"RFID Arduino"** button (purple button in the toolbar).

### Functions in `ArduinoScenarioDialog`

| Function | Role |
|---|---|
| `buildUi()` | Constructs the dialog layout: port selector, connect/disconnect button, UID label, result label, log console |
| `onRefreshPorts()` | Scans available serial ports and populates the combo box |
| `onStartClicked()` | Toggles connection: opens serial port at 9600 baud, or closes it if already open |
| `onReadyRead()` | Called every time bytes arrive from Arduino; accumulates them in `m_lineBuf` until `\n`, then parses `RFID:<uid>` lines |
| `lookupRfid(uid)` | Queries `SELECT id FROM pecheurs WHERE rfid_uid = :uid`; calls `queryAndDisplayName` on match or sends `NAME:UNKNOWN` on miss |
| `queryAndDisplayName(id)` | Queries `SELECT nom, prenom FROM pecheurs WHERE id = :id`; truncates to 16 chars; updates the result label green; calls `sendToArduino` |
| `sendToArduino(msg)` | Writes `msg + "\n"` as UTF-8 bytes to the open serial port |
| `log(msg)` | Appends a timestamped line to the console log inside the dialog |
| `setStatus(text, color)` | Updates the status label with colored text |
| `closeEvent` | Closes the serial port cleanly before the dialog is destroyed |

### Serial protocol (Qt ↔ Arduino)

| Direction | Message | Meaning |
|---|---|---|
| Arduino → Qt | `RFID:A3:4F:2B:11\n` | Card scanned, UID follows |
| Qt → Arduino | `NAME:Ali BEN SALEM\n` | Fisherman identified, name for LCD |
| Qt → Arduino | `NAME:UNKNOWN\n` | UID not in database |
| Qt → Arduino | `NAME:DB_ERROR\n` | Database query failed |

Baud rate: **9600**. All messages are plain UTF-8 text terminated with `\n`.

---

## Database Setup

Run once before the first test:

```sql
-- Add the RFID column to the fishermen table
ALTER TABLE pecheurs ADD rfid_uid VARCHAR(20);

-- Assign a card to a fisherman (fill in the real UID and ID)
UPDATE pecheurs SET rfid_uid = 'A3:4F:2B:11' WHERE id = 1;

COMMIT;
```

The UID format must match **exactly** what the Arduino prints: uppercase hex bytes separated by colons, e.g. `A3:4F:2B:11`.

---

## Step-by-Step Testing Guide

### Phase 1 — Hardware only (Arduino + Serial Monitor)

1. Wire MFRC522 and LCD as described above.
2. Upload the sketch (select board: **Arduino Uno**, correct COM port).
3. Open **Serial Monitor** → set baud to **9600**.
4. Scan a card → you should see: `RFID:A3:4F:2B:11`
5. Note the exact UID — copy it, you will need it for the DB.
6. Verify the LCD shows "Card detected" and the UID on line 2.

### Phase 2 — Database registration

```sql
UPDATE pecheurs SET rfid_uid = 'A3:4F:2B:11' WHERE id = <your fisherman id>;
COMMIT;
```

### Phase 3 — Full end-to-end test

> ⚠️ Close the Serial Monitor before starting the Qt app — they cannot share the same COM port.

1. Build and run the Qt app.
2. Go to **Gestion Pêcheurs**.
3. Click **RFID Arduino** (purple button).
4. In the dialog: select the Arduino's COM port from the dropdown → click **Connect** (button turns red).
5. Scan the card.
6. **Expected result:**
   - Dialog UID label shows the card UID.
   - Result label turns **green** and shows the fisherman's name.
   - LCD line 1: `Welcome:`  — LCD line 2: fisherman's name.
   - Console log shows: `← Arduino: RFID:A3:4F:2B:11` then `→ Arduino: NAME:Ali BEN SALEM`.

### Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| LCD stays blank / white boxes | Wrong I2C address | Change `0x27` to `0x3F` in sketch |
| LCD shows garbage | Contrast too low (parallel) | Adjust potentiometer |
| No ports in Qt dropdown | Port busy or driver missing | Close Serial Monitor; check Device Manager |
| `RFID:` received but name not found | UID format mismatch in DB | Copy UID exactly from Serial Monitor into DB |
| Dialog opens but nothing received | Wrong baud rate | Confirm both Serial Monitor and Qt use 9600 |
| SIGABRT on dialog close | (already fixed) | `WA_DeleteOnClose` was removed |
