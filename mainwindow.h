#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCamera>
#include <QMediaDevices>
#include <QMediaCaptureSession>
#include <QVideoWidget>
#include <QImageCapture>
#include <QMediaRecorder>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void populateCameras();
    void startCamera();
    void stopCamera();
    void captureImage();
    void recordVideo();

private:
    Ui::MainWindow *ui;

    QCamera *camera = nullptr;
    QMediaCaptureSession captureSession;
    QImageCapture *imageCapture = nullptr;
    QMediaRecorder *mediaRecorder = nullptr;
};

#endif // MAINWINDOW_H