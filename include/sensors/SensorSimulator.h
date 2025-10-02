#pragma once

#include "ISensor.h"
#include "SensorConfig.h"
#include "core/Sample.h"
#include "core/RingBuffer.h"
#include <thread>
#include <atomic>
#include <memory>

namespace Sensors {

/**
 * Simulated sensor that generates synthetic data in a separate thread.
 * Uses sinusoidal pattern with configurable noise.
 */
class SensorSimulator : public ISensor {
public:
    static constexpr size_t BUFFER_SIZE = 4096; // Must be power of 2
    
    explicit SensorSimulator(const SensorConfig& config);
    ~SensorSimulator() override;

    // ISensor interface
    void start() override;
    void stop() override;
    bool isRunning() const override;
    void setRateHz(double hz) override;
    double getRateHz() const override;
    int getId() const override;

    /**
     * Try to consume a sample from the internal buffer.
     * @param sample Output parameter
     * @return true if sample was available, false if buffer empty
     */
    bool tryConsumeSample(Core::Sample& sample);

    /**
     * Get the sensor configuration.
     */
    const SensorConfig& getConfig() const { return config_; }

private:
    /**
     * Worker thread function that generates samples.
     */
    void workerThread();

    /**
     * Generate a synthetic sensor value.
     * @param time Current time in seconds
     * @return Generated value
     */
    double generateValue(double time) const;

    SensorConfig config_;
    std::atomic<bool> running_;
    std::atomic<double> rateHz_;
    std::unique_ptr<std::jthread> thread_;
    Core::LockFreeRingBuffer<Core::Sample, BUFFER_SIZE> buffer_;
    double startTime_;
};

} // namespace Sensors

