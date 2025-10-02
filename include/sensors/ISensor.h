#pragma once

namespace Sensors {

/**
 * Abstract interface for sensor data sources.
 * Sensors run in separate threads and generate data samples.
 */
class ISensor {
public:
    virtual ~ISensor() = default;

    /**
     * Start the sensor data generation.
     */
    virtual void start() = 0;

    /**
     * Stop the sensor data generation.
     */
    virtual void stop() = 0;

    /**
     * Check if sensor is currently running.
     */
    virtual bool isRunning() const = 0;

    /**
     * Set the sampling rate.
     * @param hz Samples per second
     */
    virtual void setRateHz(double hz) = 0;

    /**
     * Get current sampling rate.
     * @return Samples per second
     */
    virtual double getRateHz() const = 0;

    /**
     * Get sensor identifier.
     */
    virtual int getId() const = 0;
};

} // namespace Sensors

