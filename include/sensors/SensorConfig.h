#pragma once

#include <QString>

namespace Sensors {

// Configuration for a sensor simulator
struct SensorConfig {
    int id;                     // Unique sensor identifier
    QString name;               // Display name
    double rateHz;              // Sampling rate in Hz
    double baseValue;           // Base value for signal generation
    double amplitude;           // Amplitude of variation
    double noiseLevel;          // Noise level (standard deviation)
    
    SensorConfig()
        : id(0), name("Sensor"), rateHz(100.0),
          baseValue(0.0), amplitude(1.0), noiseLevel(0.1) {}
    
    SensorConfig(int id_, const QString& name_, double rate,
                 double base = 0.0, double amp = 1.0, double noise = 0.1)
        : id(id_), name(name_), rateHz(rate),
          baseValue(base), amplitude(amp), noiseLevel(noise) {}
};

} // namespace Sensors

