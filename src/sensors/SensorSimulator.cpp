#include "sensors/SensorSimulator.h"
#include <chrono>
#include <cmath>
#include <random>

using namespace Sensors;
using namespace Core;

SensorSimulator::SensorSimulator(const SensorConfig& config)
    : config_(config)
    , running_(false)
    , rateHz_(config.rateHz)
    , startTime_(0.0)
{
}

SensorSimulator::~SensorSimulator() {
    stop();
}

void SensorSimulator::start() {
    if (running_.exchange(true)) {
        return; // Already running
    }

    thread_ = std::make_unique<std::jthread>([this](std::stop_token stoken) {
        workerThread();
    });
}

void SensorSimulator::stop() {
    if (!running_.exchange(false)) {
        return; // Already stopped
    }

    if (thread_ && thread_->joinable()) {
        thread_->request_stop();
        thread_->join();
    }
    thread_.reset();
}

bool SensorSimulator::isRunning() const {
    return running_.load();
}

void SensorSimulator::setRateHz(double hz) {
    if (hz > 0.0) {
        rateHz_.store(hz);
    }
}

double SensorSimulator::getRateHz() const {
    return rateHz_.load();
}

int SensorSimulator::getId() const {
    return config_.id;
}

bool SensorSimulator::tryConsumeSample(Sample& sample) {
    return buffer_.try_pop(sample);
}

void SensorSimulator::workerThread() {
    using namespace std::chrono;
    
    auto start = steady_clock::now();
    startTime_ = duration<double>(start.time_since_epoch()).count();
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<double> noise(0.0, config_.noiseLevel);

    uint64_t sampleCount = 0;

    while (running_.load()) {
        const double currentRate = rateHz_.load();
        const auto periodUs = microseconds(static_cast<int64_t>(1'000'000.0 / currentRate));
        
        auto targetTime = start + duration_cast<steady_clock::duration>(sampleCount * periodUs);
        std::this_thread::sleep_until(targetTime);

        if (!running_.load()) break;

        // Generate sample
        auto now = steady_clock::now();
        auto nowMs = duration_cast<milliseconds>(now.time_since_epoch()).count();
        double elapsedSec = duration<double>(now - start).count();
        
        Sample sample;
        sample.timestamp = nowMs;
        sample.sensorId = config_.id;
        sample.value = generateValue(elapsedSec) + noise(gen);

        // Try to push to buffer (non-blocking)
        if (!buffer_.push(sample)) {
            // Buffer full - this is expected under load, sample is dropped
            // In production, you might want to log this
        }

        ++sampleCount;
    }
}

double SensorSimulator::generateValue(double time) const {
    // Generate sinusoidal pattern with different frequencies per sensor
    const double frequency = 0.5 + (config_.id * 0.3); // Vary frequency by sensor ID
    const double phaseShift = config_.id * M_PI / 4.0;
    
    return config_.baseValue + 
           config_.amplitude * std::sin(2.0 * M_PI * frequency * time + phaseShift);
}

