#include "ui/ChartView.h"
#include <QChart>
#include <QLineSeries>
#include <QValueAxis>
#include <QMouseEvent>
#include <QWheelEvent>
#include <algorithm>

using namespace UI;
using namespace Core;

ChartView::ChartView(QWidget* parent)
    : QChartView(parent)
    , chart_(new QChart())
    , axisX_(new QValueAxis())
    , axisY_(new QValueAxis())
    , paused_(false)
    , timeWindowMs_(10000) // Default 10 seconds
    , latestTimestamp_(0)
    , autoYScale_(true)
    , maxPointsPerSeries_(5000)
    , isDragging_(false)
{
    // Setup chart
    chart_->legend()->setVisible(true);
    chart_->legend()->setAlignment(Qt::AlignBottom);
    chart_->setAnimationOptions(QChart::NoAnimation); // Disable for real-time performance
    
    // Setup axes
    axisX_->setTitleText("Time (s)");
    axisX_->setLabelFormat("%.1f");
    chart_->addAxis(axisX_, Qt::AlignBottom);
    
    axisY_->setTitleText("Value");
    axisY_->setLabelFormat("%.2f");
    chart_->addAxis(axisY_, Qt::AlignLeft);
    
    setChart(chart_);
    setRenderHint(QPainter::Antialiasing);
    
    // Enable mouse tracking for interactions
    setMouseTracking(true);
    setRubberBand(QChartView::RectangleRubberBand);
}

ChartView::~ChartView() {
    clearSeries();
}

void ChartView::addSeries(int sensorId, const QString& name, const QColor& color) {
    if (seriesMap_.contains(sensorId)) {
        return; // Already exists
    }

    auto* series = new QLineSeries();
    series->setName(name);
    series->setColor(color);
    
    chart_->addSeries(series);
    series->attachAxis(axisX_);
    series->attachAxis(axisY_);

    SeriesData data;
    data.series = series;
    data.name = name;
    seriesMap_[sensorId] = data;
}

void ChartView::removeSeries(int sensorId) {
    auto it = seriesMap_.find(sensorId);
    if (it != seriesMap_.end()) {
        chart_->removeSeries(it->series);
        delete it->series;
        seriesMap_.erase(it);
    }
}

void ChartView::clearSeries() {
    for (auto& data : seriesMap_) {
        chart_->removeSeries(data.series);
        delete data.series;
    }
    seriesMap_.clear();
}

void ChartView::appendSamples(const QVector<Sample>& samples) {
    if (paused_ || samples.isEmpty()) {
        return;
    }

    // Group samples by sensor ID
    QMap<int, QVector<Sample>> grouped;
    for (const auto& sample : samples) {
        grouped[sample.sensorId].append(sample);
    }

    // Add points to corresponding series
    for (auto it = grouped.begin(); it != grouped.end(); ++it) {
        int sensorId = it.key();
        const auto& sensorSamples = it.value();
        
        auto seriesIt = seriesMap_.find(sensorId);
        if (seriesIt == seriesMap_.end()) {
            continue; // No series for this sensor
        }

        for (const auto& sample : sensorSamples) {
            // Convert timestamp to seconds (relative to first sample)
            double timeInSeconds = sample.timestamp / 1000.0;
            seriesIt->points.append(QPointF(timeInSeconds, sample.value));
            latestTimestamp_ = std::max(latestTimestamp_, sample.timestamp);
        }
    }

    // Trim old data
    trimOldData();

    // Update series data
    for (auto& data : seriesMap_) {
        data.series->replace(data.points);
    }

    // Update axes
    updateAxes();
}

void ChartView::setPaused(bool paused) {
    paused_ = paused;
}

bool ChartView::isPaused() const {
    return paused_;
}

void ChartView::setTimeWindowMs(qint64 windowMs) {
    timeWindowMs_ = windowMs;
    updateAxes();
}

qint64 ChartView::getTimeWindowMs() const {
    return timeWindowMs_;
}

void ChartView::setYRange(double min, double max) {
    autoYScale_ = false;
    axisY_->setRange(min, max);
}

void ChartView::setAutoYScale(bool enabled) {
    autoYScale_ = enabled;
    if (enabled) {
        updateAxes();
    }
}

void ChartView::clearData() {
    for (auto& data : seriesMap_) {
        data.points.clear();
        data.series->clear();
    }
    latestTimestamp_ = 0;
    updateAxes();
}

void ChartView::setMaxPointsPerSeries(int maxPoints) {
    maxPointsPerSeries_ = maxPoints;
}

void ChartView::updateAxes() {
    if (latestTimestamp_ == 0) {
        axisX_->setRange(0, timeWindowMs_ / 1000.0);
        axisY_->setRange(-2, 2);
        return;
    }

    // X-axis: show the latest time window
    double latestTimeSec = latestTimestamp_ / 1000.0;
    double windowSec = timeWindowMs_ / 1000.0;
    axisX_->setRange(latestTimeSec - windowSec, latestTimeSec);

    // Y-axis: auto-scale if enabled
    if (autoYScale_) {
        double minY = std::numeric_limits<double>::max();
        double maxY = std::numeric_limits<double>::lowest();

        double cutoffTime = latestTimeSec - windowSec;
        
        for (const auto& data : seriesMap_) {
            for (const auto& point : data.points) {
                if (point.x() >= cutoffTime) {
                    minY = std::min(minY, point.y());
                    maxY = std::max(maxY, point.y());
                }
            }
        }

        if (minY < maxY) {
            // Add 10% margin
            double margin = (maxY - minY) * 0.1;
            axisY_->setRange(minY - margin, maxY + margin);
        } else {
            axisY_->setRange(-2, 2); // Default range
        }
    }
}

void ChartView::trimOldData() {
    if (latestTimestamp_ == 0) {
        return;
    }

    double latestTimeSec = latestTimestamp_ / 1000.0;
    double cutoffTime = latestTimeSec - (timeWindowMs_ / 1000.0);

    for (auto& data : seriesMap_) {
        // Remove points older than cutoff
        auto& points = data.points;
        auto it = std::remove_if(points.begin(), points.end(),
            [cutoffTime](const QPointF& p) { return p.x() < cutoffTime; });
        points.erase(it, points.end());

        // Also limit maximum points for performance
        if (points.size() > maxPointsPerSeries_) {
            int toRemove = points.size() - maxPointsPerSeries_;
            points.erase(points.begin(), points.begin() + toRemove);
        }
    }
}

void ChartView::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        isDragging_ = true;
        lastMousePos_ = event->pos();
    }
    QChartView::mousePressEvent(event);
}

void ChartView::mouseMoveEvent(QMouseEvent* event) {
    if (isDragging_) {
        // Could implement panning here if needed
    }
    QChartView::mouseMoveEvent(event);
}

void ChartView::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        isDragging_ = false;
    }
    QChartView::mouseReleaseEvent(event);
}

void ChartView::wheelEvent(QWheelEvent* event) {
    // Zoom in/out with mouse wheel
    qreal factor = event->angleDelta().y() > 0 ? 0.8 : 1.25;
    
    qint64 newWindow = static_cast<qint64>(timeWindowMs_ * factor);
    newWindow = std::max(qint64(1000), std::min(newWindow, qint64(300000))); // 1s to 5min
    
    setTimeWindowMs(newWindow);
    
    event->accept();
}

