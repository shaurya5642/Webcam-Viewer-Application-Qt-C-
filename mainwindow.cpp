#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    populateCameras();

    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::startCamera);
    connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::stopCamera);
    connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::captureImage);
    connect(ui->recordButton, &QPushButton::clicked, this, &MainWindow::recordVideo);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::populateCameras()
{
    auto cameras = QMediaDevices::videoInputs();

    if (cameras.isEmpty()) {
        QMessageBox::warning(this, "Error", "No camera found!");
        return;
    }

    for (const auto &cam : cameras) {
        ui->cameraComboBox->addItem(cam.description());
    }
}

void MainWindow::startCamera()
{
    auto cameras = QMediaDevices::videoInputs();

    if (cameras.isEmpty()) {
        QMessageBox::warning(this, "Error", "No camera available!");
        return;
    }

    int index = ui->cameraComboBox->currentIndex();

    camera = new QCamera(cameras[index]);
    imageCapture = new QImageCapture;
    mediaRecorder = new QMediaRecorder;


    captureSession.setCamera(camera);
    captureSession.setVideoOutput(ui->videoWidget);
    captureSession.setImageCapture(imageCapture);
    captureSession.setRecorder(mediaRecorder);

    camera->start();
}

void MainWindow::stopCamera()
{
    if (camera) {
        camera->stop();
        delete camera;
        camera = nullptr;
    }
}

void MainWindow::captureImage()
{
    if (!imageCapture) {
        QMessageBox::warning(this, "Error", "Start camera first!");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Save Image", "", "*.jpg");

    if (!fileName.isEmpty()) {
        imageCapture->captureToFile(fileName);
    }
}

void MainWindow::recordVideo()
{
    if (!mediaRecorder) {
        QMessageBox::warning(this, "Error", "Start camera first!");
        return;
    }

    if (mediaRecorder->recorderState() == QMediaRecorder::RecordingState) {
        mediaRecorder->stop();
        ui->recordButton->setText("Record");
    } else {
        QString fileName = QFileDialog::getSaveFileName(this, "Save Video", "", "*.mp4");

        if (!fileName.isEmpty()) {
            mediaRecorder->setOutputLocation(QUrl::fromLocalFile(fileName));
            mediaRecorder->record();
            ui->recordButton->setText("Stop Recording");
        }
    }
}