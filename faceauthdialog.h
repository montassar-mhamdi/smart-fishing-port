#ifndef FACEAUTHDIALOG_H
#define FACEAUTHDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProcess>
#include <QVector>
#include <QJsonDocument>
#include <QSerialPort>
#include <QSerialPortInfo>
//#include <opencv2/opencv.hpp>

class FaceAuthDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FaceAuthDialog(QWidget *parent = nullptr);
    ~FaceAuthDialog();

signals:
    void accessGranted(int fishermanId);

private slots:
    void processFrame();
    void onRecognizeFinished(int exitCode, QProcess::ExitStatus status);
    void onConnectLcdClicked();

private:
    struct FishermanRecord {
        int     id;
        QString nom;
        QString prenom;
    };

    // UI
    QLabel      *m_videoLabel;
    QLabel      *m_statusLabel;
    QLabel      *m_resultLabel;
    QLabel      *m_nameLabel;
    QPushButton *m_closeBtn;
    QComboBox   *m_portCombo;
    QPushButton *m_connectLcdBtn;
    QLabel      *m_lcdStatusLabel;

    // Serial (LCD)
    QSerialPort *m_serial;

    // Camera + timer
    QTimer           *m_timer;
#ifdef USE_OPENCV
    cv::VideoCapture  m_cap;
    cv::Mat           m_lastFrame;
#endif


    // Process
    QProcess *m_process;
    bool      m_processing;  // true while python is running
    int       m_frameCount;  // counter to trigger recognition every N frames
    int       m_cooldown;    // frames to hold result before re-scanning

    // Data
    QVector<FishermanRecord> m_records;  // id/name lookup
    QString m_embeddingsPath;            // /tmp/embeddings.json
    QString m_capturePath;               // /tmp/face_auth.jpg
    QString m_scriptPath;                // path to recognize.py

    void loadEmbeddingsFromDB();
    void showGranted(int id);
    void showDenied();
    void updateStatusInDB(int id);

#ifdef USE_OPENCV
    void showFrame(const cv::Mat &frame);
#endif
    void resetUI();
    void sendNameToLcd(int fishermanId);
};

#endif // FACEAUTHDIALOG_H
