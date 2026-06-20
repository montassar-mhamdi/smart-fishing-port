# Smart Fishing Port Management System

A Qt/C++ desktop application for managing fishing port operations — boats, fishermen, docks, inventory, finances — with AI-powered features and hardware integrations.

## What it does

Full port management system with real-time safety monitoring. Tracks fishermen at sea and sends automated Telegram alerts after 5.5 hours. Face recognition handles authentication. A Groq LLM (Llama 3.3) analyzes sea conditions and auto-alerts endangered crews via Telegram. Arduino + RFID handles physical access control with LCD feedback.

## Tech stack

- **C++ / Qt 6** — desktop UI, stacked widget architecture
- **Python** — face recognition (`face_recognition` library), ML prediction model
- **OpenCV** — webcam capture for face enrollment and authentication
- **Arduino** — RFID reader + OV7670 camera + LCD display over serial (115200 baud)
- **Groq API** — LLM weather danger analysis (Llama 3.3-70b)
- **Telegram Bot API** — bulk SMS alerts to fishermen at sea
- **Oracle DB / ODBC** — persistent storage for all entities
- **QtCharts** — financial statistics and dashboards
- **QR code generation** — product/inventory labeling

## Key modules

| Module | Description |
|---|---|
| `GPecheurs` | Fishermen CRUD, face auth, countdown safety timer |
| `bateaux` | Boat management and assignment |
| `quais` | Dock/quay management |
| `produits` | Product/catch inventory with AI demand prediction |
| `finances` | Financial records and charts |
| `WeatherAlertDialog` | LLM sea condition analysis + bulk alert dispatch |
| `ArduinoScenarioDialog` | RFID-triggered face recognition over serial |

## What I learned / what was hard

Integrating hardware (Arduino serial + OV7670 camera) with a Qt desktop app required building a custom binary protocol — Arduino sends RGB565 frames with a `IMG:W:H\n` header, Qt reassembles and passes them to Python for face recognition. The face recognition pipeline runs in two separate modes (webcam vs Arduino path) with shared embeddings stored in the database as 128 comma-separated floats.

## How to run

**Prerequisites:** Qt 5/6 with `sql`, `network`, `serialport`, `printsupport`, `multimedia`, `charts` modules. OpenCV 4, Python 3 with `face_recognition` and `numpy`.

```bash
# Set your credentials in connexion.cpp (DB) and smsservice.h (Telegram token)
# Set your Groq API key in weatheralertdialog.h and produits.cpp

qmake employees.pro && make -j$(nproc)
./employees
```

**Database:** Oracle DB via ODBC. Set your DSN and credentials in `connexion.cpp` before building.
