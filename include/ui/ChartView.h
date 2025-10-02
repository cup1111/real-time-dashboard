#pragma once

#include "core/Sample.h"
#include <QChartView>
#include <QMap>
#include <QVector>

QT_BEGIN_NAMESPACE
class QLineSeries;
class QChart;
class QValueAxis;
QT_END_NAMESPACE

namespace UI {

/**
 * Chart view widget that displays real-time multi-channel time-series data.
 * Supports pause, zoom, and time window adjustment.
 */
class ChartView : public QChartView {
    Q_OBJECT

public:
    explicit ChartView(QWidget* parent = nullptr);
    ~ChartView() override;

    /**
     * Add a new sensor series to the chart.
     * @param sensorId Sensor identifier
     * @param name Display name for the series
     * @param color Line color
     */
    void addSeries(int sensorId, const QString& name, const QColor& color);

    /**
     * Remove a sensor series.
     * @param sensorId Sensor identifier
     */
    void removeSeries(int sensorId);

    /**
     * Clear all series.
     */
    void clearSeries();

    /**
     * Append new samples to the chart.
     * Automatically updates axes and trims old data.
     * @param samples Vector of samples
     */
    void appendSamples(const QVector<Core::Sample>& samples);

    /**
     * Set paused state.
     * When paused, samples are still received but not displayed.
     * @param paused true to pause, false to resume
     */
    void setPaused(bool paused);

    /**
     * Check if chart is paused.
     */
    bool isPaused() const;

    /**
     * Set the time window for display.
     * @param windowMs Time window in milliseconds
     */
    void setTimeWindowMs(qint64 windowMs);

    /**
     * Get current time window.
     */
    qint64 getTimeWindowMs() const;

    /**
     * Set Y-axis range.
     * @param min Minimum value
     * @param max Maximum value
     */
    void setYRange(double min, double max);

    /**
     * Enable auto Y-axis scaling.
     * @param enabled true to enable auto-scaling
     */
    void setAutoYScale(bool enabled);

    /**
     * Clear all data points from all series.
     */
    void clearData();

    /**
     * Set maximum points per series (for performance).
     * @param maxPoints Maximum number of points to display
     */
    void setMaxPointsPerSeries(int maxPoints);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    /**
     * Update chart axes based on current data.
     */
    void updateAxes();

    /**
     * Trim old data points to maintain performance.
     */
    void trimOldData();

    struct SeriesData {
        QLineSeries* series;
        QString name;
        QVector<QPointF> points; // Cached points for efficient manipulation
    };

    QChart* chart_;
    QValueAxis* axisX_;
    QValueAxis* axisY_;
    QMap<int, SeriesData> seriesMap_;
    
    bool paused_;
    qint64 timeWindowMs_;
    qint64 latestTimestamp_;
    bool autoYScale_;
    int maxPointsPerSeries_;
    
    // Mouse interaction
    bool isDragging_;
    QPoint lastMousePos_;
};

} // namespace UI

