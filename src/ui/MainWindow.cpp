#include "ui/MainWindow.h"
#include "ui/ChartView.h"
#include "ui/ControlPanel.h"
#include "core/DataModel.h"
#include "core/Dispatcher.h"
#include "sensors/SensorSimulator.h"
#include "sensors/SensorConfig.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QStatusBar>
#include <QTimer>

using namespace UI;
using namespace Core;
using namespace Sensors;

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , chartView_(nullptr)
    , controlPanel_(nullptr)
    , dataModel_(std::make_unique<DataModel>(60000)) // 60 second window
    , dispatcher_(std::make_unique<Dispatcher>(16)) // ~60 FPS update rate
    , sensorCount_(3)
    , samplingRate_(100.0)
{
    setupUI();
    setupConnections();

    setWindowTitle("Real-time Dashboard - Multi-threaded Data Visualization");
    resize(1200, 700);

    statusBar()->showMessage("Ready - Click Start to begin data acquisition");
}

MainWindow::~MainWindow() {
    destroySensors();
}

void MainWindow::setupUI() {
    // Central widget with horizontal layout
    auto* centralWidget = new QWidget(this);
    auto* mainLayout = new QHBoxLayout(centralWidget);

    // Chart view (left side, main area)
    chartView_ = new ChartView(this);
    mainLayout->addWidget(chartView_, 1); // Stretch factor 1

    // Control panel (right side)
    controlPanel_ = new ControlPanel(this);
    controlPanel_->setFixedWidth(250);
    mainLayout->addWidget(controlPanel_);

    setCentralWidget(centralWidget);
}

void MainWindow::setupConnections() {
    // Control panel signals
    connect(controlPanel_, &ControlPanel::startRequested,
            this, &MainWindow::onStartRequested);
    connect(controlPanel_, &ControlPanel::stopRequested,
            this, &MainWindow::onStopRequested);
    connect(controlPanel_, &ControlPanel::pauseChanged,
            this, &MainWindow::onPauseChanged);
    connect(controlPanel_, &ControlPanel::timeWindowChanged,
            this, &MainWindow::onTimeWindowChanged);
    connect(controlPanel_, &ControlPanel::clearRequested,
            this, &MainWindow::onClearRequested);
    connect(controlPanel_, &ControlPanel::sensorCountChanged,
            this, &MainWindow::onSensorCountChanged);
    connect(controlPanel_, &ControlPanel::samplingRateChanged,
            this, &MainWindow::onSamplingRateChanged);

    // Dispatcher signals
    connect(dispatcher_.get(), &Dispatcher::samplesReady,
            this, &MainWindow::onSamplesReady);

    // Data model signals
    connect(dataModel_.get(), &DataModel::samplesAdded,
            chartView_, &ChartView::appendSamples);
}

void MainWindow::onStartRequested() {
    // Get current settings
    sensorCount_ = controlPanel_->property("sensorCount").toInt();
    if (sensorCount_ == 0) {
        sensorCount_ = 3; // Default
    }

    // Create sensors
    createSensors(sensorCount_, samplingRate_);

    // Setup chart series
    chartView_->clearSeries();
    const QColor colors[] = {
        QColor(255, 99, 71),   // Tomato
        QColor(70, 130, 180),  // Steel Blue
        QColor(50, 205, 50),   // Lime Green
        QColor(255, 165, 0),   // Orange
        QColor(147, 112, 219), // Medium Purple
        QColor(255, 20, 147),  // Deep Pink
        QColor(0, 206, 209),   // Dark Turquoise
        QColor(255, 215, 0),   // Gold
        QColor(138, 43, 226),  // Blue Violet
        QColor(220, 20, 60)    // Crimson
    };

    for (int i = 0; i < sensorCount_; ++i) {
        QString name = QString("Sensor %1").arg(i + 1);
        QColor color = colors[i % (sizeof(colors) / sizeof(colors[0]))];
        chartView_->addSeries(i, name, color);
    }

    // Start sensors
    for (auto& sensor : sensors_) {
        sensor->start();
    }

    // Start dispatcher
    dispatcher_->start();

    statusBar()->showMessage(QString("Running - %1 sensors at %2 Hz")
                            .arg(sensorCount_).arg(samplingRate_));
}

void MainWindow::onStopRequested() {
    // Stop dispatcher
    dispatcher_->stop();

    // Stop and destroy sensors
    destroySensors();

    statusBar()->showMessage("Stopped");
}

void MainWindow::onPauseChanged(bool paused) {
    chartView_->setPaused(paused);
    if (paused) {
        statusBar()->showMessage("Paused - Display frozen");
    } else {
        statusBar()->showMessage("Running");
    }
}

void MainWindow::onTimeWindowChanged(int seconds) {
    chartView_->setTimeWindowMs(seconds * 1000);
    dataModel_->setWindowSize(seconds * 1000);
}

void MainWindow::onClearRequested() {
    chartView_->clearData();
    dataModel_->clear();
    statusBar()->showMessage("Data cleared");
}

void MainWindow::onSensorCountChanged(int count) {
    sensorCount_ = count;
    controlPanel_->setProperty("sensorCount", count);
}

void MainWindow::onSamplingRateChanged(double rateHz) {
    samplingRate_ = rateHz;
    
    // Update existing sensors if running
    for (auto& sensor : sensors_) {
        sensor->setRateHz(rateHz);
    }
}

void MainWindow::onSamplesReady(const QVector<Sample>& samples) {
    // Add samples to data model
    dataModel_->addSamples(samples);

    // Update status periodically
    static int updateCounter = 0;
    if (++updateCounter % 60 == 0) { // Every ~1 second at 60 FPS
        updateStatusDisplay();
    }
}

void MainWindow::createSensors(int count, double rateHz) {
    destroySensors(); // Clean up any existing sensors

    sensors_.reserve(count);
    dispatcher_->clearSensors();

    for (int i = 0; i < count; ++i) {
        SensorConfig config(
            i,                          // ID
            QString("Sensor %1").arg(i + 1), // Name
            rateHz,                     // Rate
            0.0,                        // Base value
            1.0 + i * 0.2,             // Amplitude (vary by sensor)
            0.05                        // Noise level
        );

        auto sensor = std::make_shared<SensorSimulator>(config);
        sensors_.push_back(sensor);
        dispatcher_->addSensor(sensor);
    }
}

void MainWindow::destroySensors() {
    // Stop all sensors
    for (auto& sensor : sensors_) {
        sensor->stop();
    }

    sensors_.clear();
    dispatcher_->clearSensors();
}

void MainWindow::updateStatusDisplay() {
    QString status = QString("Running - %1 sensors at %2 Hz")
                    .arg(sensorCount_).arg(samplingRate_);

    // Add sample count info
    qint64 totalSamples = 0;
    for (int i = 0; i < sensorCount_; ++i) {
        totalSamples += dataModel_->getSampleCount(i);
    }
    status += QString(" | %1 samples").arg(totalSamples);

    controlPanel_->updateStatus(status);
    statusBar()->showMessage(status);
}

