#ifndef FACEENROLLDIALOG_H
#define FACEENROLLDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProcess>
//#include <opencv2/opencv.hpp>

class FaceEnrollDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FaceEnrollDialog(int fishermanId, QWidget *parent = nullptr);
    ~FaceEnrollDialog();

private slots:
    void showPreview();
    void onCaptureClicked();
    void onEnrollFinished(int exitCode, QProcess::ExitStatus status);

private:
    int              m_fishermanId;
    QLabel          *m_preview;
    QLabel          *m_status;
    QPushButton     *m_captureBtn;
    QTimer          *m_previewTimer;
#ifdef USE_OPENCV
    cv::VideoCapture  m_cap;
    cv::Mat           m_lastFrame;
#endif
    QProcess        *m_process;
    QString          m_capturePath;
    QString          m_scriptPath;
};

#endif // FACEENROLLDIALOG_H
