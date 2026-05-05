# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
# Configure and build (from project root)
qmake employees.pro && make -j$(nproc)

# Or open in Qt Creator and use Build > Build Project
# Build output goes to the build/ directory

# Run the application
./employees   # or build/employees depending on make output location
```

**Prerequisites:** Qt 5/6 with `sql`, `network`, `serialport`, `printsupport`, `multimedia`, `charts` modules. OpenCV 4 (`/usr/include/opencv4`), linked against `opencv_core`, `opencv_imgproc`, `opencv_highgui`, `opencv_objdetect`, `opencv_face`, `opencv_videoio`, `opencv_imgcodecs`. Python 3 with `face_recognition`, `numpy` packages.

## Database

Uses **ODBC** (`QODBC` driver) connecting to DSN `final_db` with hardcoded credentials in `connexion.cpp`. `Connexion` is a singleton — call `Connexion::getInstance()->connectDB()` before any `QSqlQuery`. The DB is assumed open for the lifetime of the app after `main()` triggers the startup reset of `pecheurs.statut`.

Key tables: `pecheurs` (fishermen, has `face_embedding` TEXT storing 128 comma-separated floats, `statut`, `departure_time`, `warned_5h30`), `bateaux`, `quais`, `produits`, `employes`.

## Architecture

The app is a Qt Widgets desktop application. `employees` (QMainWindow) owns a stacked widget and delegates each page to a **controller object**:

| Controller | Page | Domain |
|---|---|---|
| `GPecheurs` | `page_pecheurs` | Fishermen CRUD + auth + SMS alerts |
| `bateaux` | `page_bateaux` | Boat management |
| `quais` | `page_quais` | Dock/quay management |
| `produits` | `page_produits` | Product/catch inventory |
| `finances` | `page_finances` | Financial records |

Controllers are `QObject`s (not widgets) that receive a pointer to their pre-built `QWidget` page and resolve child widgets via `findChild<T*>("objectName")` in their constructor.

## Face Recognition Flow

Two separate paths, both using the `face_recognition` Python library:

1. **Webcam path** (`FaceAuthDialog` + `FaceEnrollDialog`): Uses OpenCV (`cv::VideoCapture`) directly in C++ to grab frames, saves a JPEG to `/tmp/`, then spawns `recognize.py` as a `QProcess`. Embeddings are written to `/tmp/embeddings.json` from the DB before recognition starts. `enroll.py` accepts an image path and prints 128 CSV floats to stdout, which Qt reads and stores in `pecheurs.face_embedding`.

2. **Arduino path** (`ArduinoScenarioDialog`): Arduino sends an OV7670 camera frame over serial as a binary RGB565 blob preceded by a `IMG:W:H\n` header. Qt reassembles it, saves to JPEG, then spawns `recognize_arduino.py` with embeddings passed directly as CLI args (`id:emb1,emb2,...`). Result is sent back to Arduino as `NAME:<name>` over the same serial port for LCD display.

## External Services

- **Telegram Bot** (`SmsService`): Sends alerts via the Bot API. Token is hardcoded in `smsservice.h`. `sendMessage(chatId, text)` / `sendBulk(chatIds, text)`.
- **Groq LLM API** (`WeatherAlertDialog`): Calls `llama-3.3-70b-versatile` to analyze sea conditions and produce a danger level (1–3). API key hardcoded in `weatheralertdialog.h`. The dialog also calls `SmsService` to bulk-send SMS alerts to fishermen currently at sea.
- **Archive TCP server** (`ArchiveClient`): Sends pipe-delimited transaction rows over TCP to a local archive server for persistent storage.

## SMS / Countdown Logic

`GPecheurs` owns a `QTimer` (`m_countdownTimer`) that ticks every second. It tracks fishermen at sea via `m_countdownMap` (fishermanId → departure QDateTime). At 5h30 elapsed it fires a Telegram alert via `SmsService` and sets `warned_5h30 = 1` in the DB. On app startup (`main.cpp`), all fishermen are reset to `Inactif` with `departure_time = NULL`.

## Stylesheet

Global dark maritime theme loaded from `maritime-dark.qss` (embedded via `resources.qrc` at `:/styles/maritime-dark.qss`) and applied at startup with `app.setStyleSheet(...)`.

## LCD / Serial Protocol

Arduino serial communication uses 115200 baud, 8N1. Qt sends plain UTF-8 text lines terminated with `\n`. The Arduino LCD expects `NAME:<up-to-16-chars>` — names are truncated to 16 characters before sending (`queryAndDisplayName` in `arduinoscenariodialog.cpp:409`).
