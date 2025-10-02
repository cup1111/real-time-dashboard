#include "core/Dispatcher.h"
#include "sensors/SensorSimulator.h"

using namespace Core;

Dispatcher::Dispatcher(int updateIntervalMs, QObject* parent)
    : QObject(parent)
    , timer_(new QTimer(this))
    , updateIntervalMs_(updateIntervalMs)
{
    connect(timer_, &QTimer::timeout, this, &Dispatcher::onTimerTick);
    timer_->setInterval(updateIntervalMs_);
}

Dispatcher::~Dispatcher() {
    stop();
}

void Dispatcher::addSensor(std::shared_ptr<Sensors::SensorSimulator> sensor) {
    if (sensor) {
        sensors_.push_back(sensor);
    }
}

void Dispatcher::clearSensors() {
    sensors_.clear();
}

void Dispatcher::start() {
    if (!timer_->isActive()) {
        timer_->start();
    }
}

void Dispatcher::stop() {
    timer_->stop();
}

bool Dispatcher::isRunning() const {
    return timer_->isActive();
}

void Dispatcher::setUpdateInterval(int intervalMs) {
    updateIntervalMs_ = intervalMs;
    timer_->setInterval(intervalMs);
}

int Dispatcher::getUpdateInterval() const {
    return updateIntervalMs_;
}

void Dispatcher::onTimerTick() {
    QVector<Sample> samples = pullBatch();
    
    if (!samples.isEmpty()) {
        emit samplesReady(samples);
    }
}

QVector<Sample> Dispatcher::pullBatch() {
    QVector<Sample> batch;
    batch.reserve(1024); // Pre-allocate for efficiency

    // Pull samples from all sensors
    for (auto& sensor : sensors_) {
        if (!sensor) continue;

        Sample sample;
        // Pull all available samples from this sensor
        while (sensor->tryConsumeSample(sample)) {
            batch.append(sample);
        }
    }

    return batch;
}

