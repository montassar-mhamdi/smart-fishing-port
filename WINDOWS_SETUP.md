# Windows Setup Guide — Port Manager Qt Project

This file is meant to be given to Claude along with the project folder.
It describes the face recognition system and the exact file changes needed to make the project compile and run on Windows.

---

## What This Project Does (Face Recognition Overview)

The app is a Qt Widgets desktop application for managing a fishing port.
It has a **biometric access control** feature built on two flows:

### Flow 1 — Webcam (FaceAuthDialog + FaceEnrollDialog)
- C++ opens the webcam using **OpenCV** (`cv::VideoCapture`)
- Every ~1.5 seconds it saves a JPEG frame to the Windows temp folder (`%TEMP%\face_auth.jpg`)
- It then spawns **Python** as a subprocess running `recognize.py`, passing the image path and an embeddings JSON file
- `recognize.py` uses the `face_recognition` Python library to compute a 128-float face embedding and compares it against all registered fishermen
- It prints `MATCH:<id>`, `UNKNOWN`, or `NO_FACE` to stdout — Qt reads this and shows the result
- **Enrollment** works the same way: captures a frame, runs `enroll.py`, which prints 128 comma-separated floats to stdout, Qt saves them to the Oracle DB column `pecheurs.face_embedding`

### Flow 2 — Arduino Camera (ArduinoScenarioDialog)
- Arduino sends a raw RGB565 image blob over serial preceded by `IMG:W:H\n`
- Qt reassembles it, saves to JPEG, then runs `recognize_arduino.py`
- Result is sent back to Arduino as `NAME:<name>\n` for the LCD display

### Python Scripts Summary
| Script | Input | Output |
|---|---|---|
| `enroll.py` | image path | 128 floats as CSV string |
| `recognize.py` | image path + embeddings.json path | `MATCH:id` / `UNKNOWN` / `NO_FACE` |
| `recognize_arduino.py` | image path + `id:f1,f2,...` CLI args | `MATCH:id` / `UNKNOWN` / `NO_FACE` |

---

## Files That Must Be Modified for Windows

### 1. `employees.pro` — OpenCV paths

**Find and replace these two lines:**
```
INCLUDEPATH += /usr/include/opencv4
LIBS += -lopencv_core -lopencv_imgproc -lopencv_highgui -lopencv_objdetect -lopencv_face -lopencv_videoio -lopencv_imgcodecs
```

**Replace with (adjust the path to wherever you installed OpenCV):**
```
# If you used vcpkg:
INCLUDEPATH += C:/vcpkg/installed/x64-windows/include
LIBS += -LC:/vcpkg/installed/x64-windows/lib \
        -lopencv_core4 -lopencv_imgproc4 -lopencv_highgui4 \
        -lopencv_objdetect4 -lopencv_face4 -lopencv_videoio4 -lopencv_imgcodecs4

# If you used the official OpenCV installer (e.g., extracted to C:\opencv):
# INCLUDEPATH += C:/opencv/build/include
# LIBS += -LC:/opencv/build/x64/mingw/lib \
#         -lopencv_core480 -lopencv_imgproc480 -lopencv_highgui480 \
#         -lopencv_objdetect480 -lopencv_face480 -lopencv_videoio480 -lopencv_imgcodecs480
# (replace 480 with your actual OpenCV version number)
```

Also add at the end of the `.pro` file to copy OpenCV DLLs next to the executable:
```
# Copy OpenCV DLLs to build output (vcpkg path — adjust if needed)
win32 {
    OpenCV_DLLs.files = C:/vcpkg/installed/x64-windows/bin/opencv_core4.dll \
                        C:/vcpkg/installed/x64-windows/bin/opencv_imgproc4.dll \
                        C:/vcpkg/installed/x64-windows/bin/opencv_highgui4.dll \
                        C:/vcpkg/installed/x64-windows/bin/opencv_objdetect4.dll \
                        C:/vcpkg/installed/x64-windows/bin/opencv_face4.dll \
                        C:/vcpkg/installed/x64-windows/bin/opencv_videoio4.dll \
                        C:/vcpkg/installed/x64-windows/bin/opencv_imgcodecs4.dll
    OpenCV_DLLs.path = $$OUT_PWD
    INSTALLS += OpenCV_DLLs
}
```

---

### 2. `faceauthdialog.cpp` — Python command + serial port filter

**Line 247 — change `python3` to `python`:**
```cpp
// BEFORE:
m_process->start("python3",
                 {m_scriptPath, m_capturePath, m_embeddingsPath});

// AFTER:
m_process->start("python",
                 {m_scriptPath, m_capturePath, m_embeddingsPath});
```

**Lines 82–86 — fix serial port filter for Windows (COM ports, not ttyACM/ttyUSB):**
```cpp
// BEFORE:
for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
    const QString name = info.portName();
    if (name.startsWith("ttyACM") || name.startsWith("ttyUSB"))
        m_portCombo->addItem(name);
}

// AFTER:
for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
    m_portCombo->addItem(info.portName());  // shows all COM ports on Windows
}
```

---

### 3. `faceenrolldialog.cpp` — Python command

**Line 133 — change `python3` to `python`:**
```cpp
// BEFORE:
m_process->start("python3", {m_scriptPath, m_capturePath});

// AFTER:
m_process->start("python", {m_scriptPath, m_capturePath});
```

---

### 4. `arduinoscenariodialog.cpp` — Python command

Search for any `python3` call in this file and change it to `python`.
Example (the exact line may vary):
```cpp
// BEFORE:
m_process->start("python3", args);

// AFTER:
m_process->start("python", args);
```

---

### 5. `connexion.cpp` — Database credentials

The username and password are hardcoded. Change them to match your Oracle DB:
```cpp
// BEFORE:
db.setDatabaseName("final_db");
db.setUserName("MONTASSAR_MHAMDI");
db.setPassword("esprit18");

// AFTER:
db.setDatabaseName("final_db");   // keep this — it matches the ODBC DSN name
db.setUserName("YOUR_USERNAME");  // replace with your Oracle username
db.setPassword("YOUR_PASSWORD");  // replace with your Oracle password
```

The DSN name `final_db` must also be created in **Windows ODBC Data Source Administrator**:
- Press `Win + R` → type `odbcad32` → Enter (use the 64-bit version)
- System DSN tab → Add → choose Oracle ODBC driver
- Name it exactly: `final_db`
- Fill in server host, port (usually 1521), and service name from the database you received

---

### 6. Python scripts — copy to executable folder

After building, the `.py` files must be in the **same folder as `employees.exe`**.
The C++ code looks for them here:
```cpp
m_scriptPath = QApplication::applicationDirPath() + "/recognize.py";
m_scriptPath = QApplication::applicationDirPath() + "/enroll.py";
```

Copy `enroll.py`, `recognize.py`, and `recognize_arduino.py` into the build output folder (where `employees.exe` is generated).

---

## Build Steps (Qt Creator on Windows)

1. Open Qt Creator → Open Project → select `employees.pro`
2. Configure with your installed Qt kit (MinGW 64-bit recommended)
3. Make all the file changes listed above
4. Build → Build Project (`Ctrl+B`)
5. Copy the three `.py` files into the build output folder
6. Run the application

---

## Dependency Checklist

| Dependency | How to install |
|---|---|
| Qt (sql, network, serialport, printsupport, multimedia, charts) | Qt Maintenance Tool — check all modules |
| MinGW 64-bit compiler | Qt Maintenance Tool |
| OpenCV 4 C++ | `vcpkg install opencv4:x64-windows` (see Step 1 above) |
| Python 3.11 | `winget install Python.Python.3.11` |
| CMake | `winget install Kitware.CMake` |
| Visual C++ Build Tools | `winget install Microsoft.VisualStudio.2022.BuildTools --override "--quiet --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"` |
| numpy | `pip install numpy` |
| dlib | `pip install dlib` (if fails: use pre-built wheel from github.com/z-mahmud22/Dlib_Windows_Python3.x) |
| face_recognition | `pip install face_recognition` |
| Oracle ODBC driver | Download from Oracle website, then configure DSN `final_db` in odbcad32 |

---

## Common Errors and Fixes

| Error | Fix |
|---|---|
| `recognize.py introuvable` | Copy `.py` files into the same folder as `employees.exe` |
| Camera does not open | Make sure no other app (Teams, Zoom) is using the webcam |
| `NO_FACE` always returned | Make sure face is well lit and centered; `face_recognition` is strict |
| `QODBC: Unable to connect` | Check ODBC DSN name is exactly `final_db`, driver is installed, credentials match |
| OpenCV DLL not found at runtime | Copy OpenCV `.dll` files from `C:/vcpkg/installed/x64-windows/bin/` next to `employees.exe` |
| `python` not found | Make sure Python was installed with "Add to PATH" checked; reopen terminal after install |
