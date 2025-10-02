#include "ui/ControlPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QSlider>
#include <QSpinBox>
#include <QLabel>
#include <QCheckBox>

using namespace UI;

ControlPanel::ControlPanel(QWidget* parent)
    : QWidget(parent)
    , running_(false)
{
    setupUI();
}

void ControlPanel::setupUI() {
    auto* mainLayout = new QVBoxLayout(this);

    // Control buttons group
    auto* controlGroup = new QGroupBox("Control", this);
    auto* controlLayout = new QVBoxLayout(controlGroup);

    startButton_ = new QPushButton("Start", this);
    stopButton_ = new QPushButton("Stop", this);
    clearButton_ = new QPushButton("Clear Data", this);
    pauseCheckBox_ = new QCheckBox("Pause Display", this);

    stopButton_->setEnabled(false);

    controlLayout->addWidget(startButton_);
    controlLayout->addWidget(stopButton_);
    controlLayout->addWidget(pauseCheckBox_);
    controlLayout->addWidget(clearButton_);

    // Settings group
    auto* settingsGroup = new QGroupBox("Settings", this);
    auto* settingsLayout = new QVBoxLayout(settingsGroup);

    // Sensor count
    auto* sensorLayout = new QHBoxLayout();
    sensorLayout->addWidget(new QLabel("Sensors:", this));
    sensorCountSpinBox_ = new QSpinBox(this);
    sensorCountSpinBox_->setRange(1, 10);
    sensorCountSpinBox_->setValue(3);
    sensorLayout->addWidget(sensorCountSpinBox_);
    settingsLayout->addLayout(sensorLayout);

    // Sampling rate
    auto* rateLayout = new QHBoxLayout();
    rateLayout->addWidget(new QLabel("Rate (Hz):", this));
    samplingRateSpinBox_ = new QSpinBox(this);
    samplingRateSpinBox_->setRange(10, 5000);
    samplingRateSpinBox_->setValue(100);
    rateLayout->addWidget(samplingRateSpinBox_);
    settingsLayout->addLayout(rateLayout);

    // Time window
    auto* windowLayout = new QVBoxLayout();
    timeWindowLabel_ = new QLabel("Time Window: 10s", this);
    windowLayout->addWidget(timeWindowLabel_);
    
    timeWindowSlider_ = new QSlider(Qt::Horizontal, this);
    timeWindowSlider_->setRange(1, 60); // 1 to 60 seconds
    timeWindowSlider_->setValue(10);
    windowLayout->addWidget(timeWindowSlider_);
    settingsLayout->addLayout(windowLayout);

    // Status display
    auto* statusGroup = new QGroupBox("Status", this);
    auto* statusLayout = new QVBoxLayout(statusGroup);
    statusLabel_ = new QLabel("Ready", this);
    statusLabel_->setWordWrap(true);
    statusLayout->addWidget(statusLabel_);

    // Add all groups to main layout
    mainLayout->addWidget(controlGroup);
    mainLayout->addWidget(settingsGroup);
    mainLayout->addWidget(statusGroup);
    mainLayout->addStretch();

    // Connect signals
    connect(startButton_, &QPushButton::clicked, this, [this]() {
        running_ = true;
        startButton_->setEnabled(false);
        stopButton_->setEnabled(true);
        sensorCountSpinBox_->setEnabled(false);
        samplingRateSpinBox_->setEnabled(false);
        emit startRequested();
    });

    connect(stopButton_, &QPushButton::clicked, this, [this]() {
        running_ = false;
        startButton_->setEnabled(true);
        stopButton_->setEnabled(false);
        sensorCountSpinBox_->setEnabled(true);
        samplingRateSpinBox_->setEnabled(true);
        emit stopRequested();
    });

    connect(clearButton_, &QPushButton::clicked, this, &ControlPanel::clearRequested);
    
    connect(pauseCheckBox_, &QCheckBox::toggled, this, &ControlPanel::pauseChanged);

    connect(timeWindowSlider_, &QSlider::valueChanged, this, [this](int value) {
        timeWindowLabel_->setText(QString("Time Window: %1s").arg(value));
        emit timeWindowChanged(value);
    });

    connect(sensorCountSpinBox_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &ControlPanel::sensorCountChanged);

    connect(samplingRateSpinBox_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int value) {
        emit samplingRateChanged(static_cast<double>(value));
    });
}

bool ControlPanel::isRunning() const {
    return running_;
}

int ControlPanel::getTimeWindow() const {
    return timeWindowSlider_->value();
}

void ControlPanel::updateStatus(const QString& status) {
    statusLabel_->setText(status);
}

