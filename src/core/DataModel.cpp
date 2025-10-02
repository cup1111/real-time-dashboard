#include "core/DataModel.h"
#include <algorithm>

using namespace Core;

DataModel::DataModel(qint64 windowSizeMs, QObject* parent)
    : QObject(parent)
    , windowSizeMs_(windowSizeMs)
    , latestTimestamp_(0)
{
}

void DataModel::addSamples(const QVector<Sample>& samples) {
    if (samples.isEmpty()) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        
        for (const auto& sample : samples) {
            sensorData_[sample.sensorId].push_back(sample);
            latestTimestamp_ = std::max(latestTimestamp_, sample.timestamp);
        }

        // Purge old samples to maintain window size
        purgeOldSamples(latestTimestamp_);
    }

    emit samplesAdded(samples);
}

QVector<Sample> DataModel::getSamples(int sensorId, qint64 startTime, qint64 endTime) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    QVector<Sample> result;
    auto it = sensorData_.find(sensorId);
    if (it == sensorData_.end()) {
        return result;
    }

    const auto& samples = it.value();
    for (const auto& sample : samples) {
        if (sample.timestamp >= startTime && sample.timestamp <= endTime) {
            result.append(sample);
        }
    }

    return result;
}

QVector<Sample> DataModel::getAllSamples(int sensorId) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    QVector<Sample> result;
    auto it = sensorData_.find(sensorId);
    if (it == sensorData_.end()) {
        return result;
    }

    const auto& samples = it.value();
    for (const auto& sample : samples) {
        result.append(sample);
    }

    return result;
}

QList<int> DataModel::getSensorIds() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return sensorData_.keys();
}

std::pair<qint64, qint64> DataModel::getTimeRange() const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    qint64 minTime = std::numeric_limits<qint64>::max();
    qint64 maxTime = std::numeric_limits<qint64>::min();

    for (const auto& samples : sensorData_) {
        if (!samples.empty()) {
            minTime = std::min(minTime, samples.front().timestamp);
            maxTime = std::max(maxTime, samples.back().timestamp);
        }
    }

    if (minTime > maxTime) {
        return {0, 0}; // No data
    }

    return {minTime, maxTime};
}

void DataModel::setWindowSize(qint64 windowSizeMs) {
    std::lock_guard<std::mutex> lock(mutex_);
    windowSizeMs_ = windowSizeMs;
    purgeOldSamples(latestTimestamp_);
}

qint64 DataModel::getWindowSize() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return windowSizeMs_;
}

void DataModel::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    sensorData_.clear();
    latestTimestamp_ = 0;
}

size_t DataModel::getSampleCount(int sensorId) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = sensorData_.find(sensorId);
    if (it == sensorData_.end()) {
        return 0;
    }
    return it.value().size();
}

void DataModel::purgeOldSamples(qint64 currentTime) {
    // Must be called with mutex locked
    const qint64 cutoffTime = currentTime - windowSizeMs_;

    for (auto& samples : sensorData_) {
        // Remove samples older than cutoff time
        while (!samples.empty() && samples.front().timestamp < cutoffTime) {
            samples.pop_front();
        }
    }
}

