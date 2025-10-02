#pragma once

#include "Sample.h"
#include <QObject>
#include <QTimer>
#include <QVector>
#include <memory>
#include <vector>

namespace Sensors {
    class SensorSimulator;
}

namespace Core {

/**
 * Dispatcher pulls samples from sensor buffers periodically and
 * emits Qt signals on the main thread for UI updates.
 * Acts as a bridge between worker threads and the UI thread.
 */
class Dispatcher : public QObject {
    Q_OBJECT

public:
    explicit Dispatcher(int updateIntervalMs = 16, QObject* parent = nullptr);
    ~Dispatcher();

    /**
     * Add a sensor to monitor.
     * @param sensor Shared pointer to sensor simulator
     */
    void addSensor(std::shared_ptr<Sensors::SensorSimulator> sensor);

    /**
     * Remove all sensors.
     */
    void clearSensors();

    /**
     * Start dispatching (pulls samples periodically).
     */
    void start();

    /**
     * Stop dispatching.
     */
    void stop();

    /**
     * Check if dispatcher is running.
     */
    bool isRunning() const;

    /**
     * Set update interval.
     * @param intervalMs Interval in milliseconds
     */
    void setUpdateInterval(int intervalMs);

    /**
     * Get current update interval.
     */
    int getUpdateInterval() const;

signals:
    /**
     * Emitted when new samples are ready.
     * Guaranteed to be emitted on the main thread.
     * @param samples Batch of samples from all sensors
     */
    void samplesReady(const QVector<Core::Sample>& samples);

private slots:
    /**
     * Timer callback to pull samples from sensors.
     */
    void onTimerTick();

private:
    /**
     * Pull a batch of samples from all sensors.
     * @return Vector of samples
     */
    QVector<Sample> pullBatch();

    QTimer* timer_;
    std::vector<std::shared_ptr<Sensors::SensorSimulator>> sensors_;
    int updateIntervalMs_;
};

} // namespace Core

