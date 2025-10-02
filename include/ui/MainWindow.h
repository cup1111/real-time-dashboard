#pragma once

#include <QMainWindow>
#include <memory>
#include <vector>

namespace Core {
    class DataModel;
    class Dispatcher;
}

namespace Sensors {
    class SensorSimulator;
}

namespace UI {
    class ChartView;
    class ControlPanel;
}

namespace UI {

/**
 * Main window of the real-time dashboard application.
 * Manages the overall application lifecycle and coordinates between
 * sensors, dispatcher, data model, and UI components.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void onStartRequested();
    void onStopRequested();
    void onPauseChanged(bool paused);
    void onTimeWindowChanged(int seconds);
    void onClearRequested();
    void onSensorCountChanged(int count);
    void onSamplingRateChanged(double rateHz);
    void onSamplesReady(const QVector<Core::Sample>& samples);

private:
    void setupUI();
    void setupConnections();
    void createSensors(int count, double rateHz);
    void destroySensors();
    void updateStatusDisplay();

    // UI components
    ChartView* chartView_;
    ControlPanel* controlPanel_;

    // Core components
    std::unique_ptr<Core::DataModel> dataModel_;
    std::unique_ptr<Core::Dispatcher> dispatcher_;
    std::vector<std::shared_ptr<Sensors::SensorSimulator>> sensors_;

    // State
    int sensorCount_;
    double samplingRate_;
};

} // namespace UI

