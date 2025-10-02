#pragma once

#include <QtCore/qglobal.h>

namespace Core {

// Data sample structure from sensors
struct Sample {
    qint64 timestamp;    // Timestamp in milliseconds since epoch
    double value;        // Sensor value
    int sensorId;        // Sensor identifier

    Sample() : timestamp(0), value(0.0), sensorId(-1) {}
    
    Sample(qint64 ts, double val, int id)
        : timestamp(ts), value(val), sensorId(id) {}
};

} // namespace Core

