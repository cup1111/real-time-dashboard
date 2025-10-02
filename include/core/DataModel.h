#pragma once

#include "Sample.h"
#include <QObject>
#include <QVector>
#include <QMap>
#include <deque>
#include <mutex>

namespace Core {

/**
 * Thread-safe data model that manages time-series data for multiple sensors.
 * Maintains a sliding window of historical data for each sensor.
 */
class DataModel : public QObject {
    Q_OBJECT

public:
    explicit DataModel(qint64 windowSizeMs = 60000, QObject* parent = nullptr);

    /**
     * Add samples to the model (thread-safe).
     * Old samples outside the time window are automatically purged.
     * @param samples Vector of samples to add
     */
    void addSamples(const QVector<Sample>& samples);

    /**
     * Get all samples for a specific sensor within a time range.
     * @param sensorId Sensor identifier
     * @param startTime Start of time range (ms)
     * @param endTime End of time range (ms)
     * @return Vector of samples within the range
     */
    QVector<Sample> getSamples(int sensorId, qint64 startTime, qint64 endTime) const;

    /**
     * Get all samples for a sensor.
     */
    QVector<Sample> getAllSamples(int sensorId) const;

    /**
     * Get list of all sensor IDs that have data.
     */
    QList<int> getSensorIds() const;

    /**
     * Get the time range of available data.
     * @return Pair of (earliest timestamp, latest timestamp)
     */
    std::pair<qint64, qint64> getTimeRange() const;

    /**
     * Set the time window size for data retention.
     * @param windowSizeMs Window size in milliseconds
     */
    void setWindowSize(qint64 windowSizeMs);

    /**
     * Get current window size.
     */
    qint64 getWindowSize() const;

    /**
     * Clear all data.
     */
    void clear();

    /**
     * Get number of samples for a sensor.
     */
    size_t getSampleCount(int sensorId) const;

signals:
    /**
     * Emitted when new samples are added.
     * @param samples Newly added samples
     */
    void samplesAdded(const QVector<Sample>& samples);

private:
    /**
     * Purge old samples outside the time window.
     * Must be called with mutex locked.
     */
    void purgeOldSamples(qint64 currentTime);

    mutable std::mutex mutex_;
    QMap<int, std::deque<Sample>> sensorData_;  // Sensor ID -> samples
    qint64 windowSizeMs_;
    qint64 latestTimestamp_;
};

} // namespace Core

