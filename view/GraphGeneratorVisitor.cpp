#include "GraphGeneratorVisitor.h"
#include "model/HeartRateDataPoint.h"
#include "model/BloodOxygenDataPoint.h"
#include "model/BloodPressureDataPoint.h"

GraphGeneratorVisitor::GraphGeneratorVisitor(QChart* existingChart)
    : chart(existingChart ? existingChart : new QChart())
{
}

GraphGeneratorVisitor::~GraphGeneratorVisitor()
{
    if (!chart) {
        delete chart;
    }
}

void GraphGeneratorVisitor::setupChart(const QString& title)
{
    chart->removeAllSeries();
    chart->setTitle(title);
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
}

QChart* GraphGeneratorVisitor::getChart() const
{
    return chart;
}

void GraphGeneratorVisitor::visit(const HeartRateSensor* sensor)
{
    setupChart("Heart Rate");
    updateHeartRateChart(sensor);
}

void GraphGeneratorVisitor::visit(const BloodOxygenSensor* sensor)
{
    setupChart("Blood Oxygen");
    updateBloodOxygenChart(sensor);
}

void GraphGeneratorVisitor::visit(const BloodPressureSensor* sensor)
{
    setupChart("Blood Pressure");
    updateBloodPressureChart(sensor);
}

void GraphGeneratorVisitor::updateHeartRateChart(const HeartRateSensor* sensor)
{
    QLineSeries* series = new QLineSeries();
    series->setName("Heart Rate");

    const auto& dataPoints = sensor->getDataPoints();
    for (const DataPoint* dp : dataPoints) {
        const HeartRateDataPoint* hrdp = dynamic_cast<const HeartRateDataPoint*>(dp);
        if (hrdp) {
            series->append(hrdp->getTimestamp(), hrdp->getHeartRate());
        }
    }

    chart->addSeries(series);
    chart->createDefaultAxes();
    chart->axes(Qt::Horizontal).first()->setTitleText("Time");
    chart->axes(Qt::Vertical).first()->setTitleText("Heart Rate (bpm)");
}

void GraphGeneratorVisitor::updateBloodOxygenChart(const BloodOxygenSensor* sensor)
{
    QLineSeries* series = new QLineSeries();
    series->setName("Blood Oxygen");

    const auto& dataPoints = sensor->getDataPoints();
    for (const DataPoint* dp : dataPoints) {
        const BloodOxygenDataPoint* bodp = dynamic_cast<const BloodOxygenDataPoint*>(dp);
        if (bodp) {
            series->append(bodp->getTimestamp(), bodp->getOxygenLevel());
        }
    }

    chart->addSeries(series);
    chart->createDefaultAxes();
    chart->axes(Qt::Horizontal).first()->setTitleText("Time");
    chart->axes(Qt::Vertical).first()->setTitleText("Oxygen Level (%)");
    chart->axes(Qt::Vertical).first()->setRange(90, 100);  // Typical range for blood oxygen
}

void GraphGeneratorVisitor::updateBloodPressureChart(const BloodPressureSensor* sensor)
{
    QLineSeries* systolicSeries = new QLineSeries();
    QLineSeries* diastolicSeries = new QLineSeries();
    systolicSeries->setName("Systolic");
    diastolicSeries->setName("Diastolic");

    const auto& dataPoints = sensor->getDataPoints();
    for (const DataPoint* dp : dataPoints) {
        const BloodPressureDataPoint* bpdp = dynamic_cast<const BloodPressureDataPoint*>(dp);
        if (bpdp) {
            systolicSeries->append(bpdp->getTimestamp(), bpdp->getSystolic());
            diastolicSeries->append(bpdp->getTimestamp(), bpdp->getDiastolic());
        }
    }

    chart->addSeries(systolicSeries);
    chart->addSeries(diastolicSeries);
    chart->createDefaultAxes();
    chart->axes(Qt::Horizontal).first()->setTitleText("Time");
    chart->axes(Qt::Vertical).first()->setTitleText("Blood Pressure (mmHg)");
}
