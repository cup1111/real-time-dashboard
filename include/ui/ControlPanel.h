#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
class QPushButton;
class QSlider;
class QSpinBox;
class QLabel;
class QCheckBox;
QT_END_NAMESPACE

namespace UI {

/**
 * Control panel widget for controlling the dashboard.
 * Provides start/stop, sampling rate, pause, zoom controls.
 */
class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget* parent = nullptr);

    /**
     * Check if system is running.
     */
    bool isRunning() const;

    /**
     * Get current time window setting (seconds).
     */
    int getTimeWindow() const;

signals:
    /**
     * Emitted when start button is clicked.
     */
    void startRequested();

    /**
     * Emitted when stop button is clicked.
     */
    void stopRequested();

    /**
     * Emitted when pause state changes.
     * @param paused true if paused, false if running
     */
    void pauseChanged(bool paused);

    /**
     * Emitted when time window changes.
     * @param seconds Time window in seconds
     */
    void timeWindowChanged(int seconds);

    /**
     * Emitted when clear button is clicked.
     */
    void clearRequested();

    /**
     * Emitted when sensor count changes.
     * @param count Number of sensors
     */
    void sensorCountChanged(int count);

    /**
     * Emitted when sampling rate changes.
     * @param rateHz Sampling rate in Hz
     */
    void samplingRateChanged(double rateHz);

public slots:
    /**
     * Update the status display.
     */
    void updateStatus(const QString& status);

private:
    void setupUI();

    QPushButton* startButton_;
    QPushButton* stopButton_;
    QPushButton* clearButton_;
    QCheckBox* pauseCheckBox_;
    
    QSpinBox* sensorCountSpinBox_;
    QSpinBox* samplingRateSpinBox_;
    QSlider* timeWindowSlider_;
    QLabel* timeWindowLabel_;
    QLabel* statusLabel_;
    
    bool running_;
};

} // namespace UI

