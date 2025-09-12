#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include "ChartWidget_global.h"
#include <QtCharts/QtCharts>

class CHARTWIDGET_EXPORT ChartWidget : public QChartView {
    Q_OBJECT

public:
    ChartWidget(qreal x_min, qreal x_max, qreal y_min, qreal y_max, QWidget *parent = Q_NULLPTR);
    ChartWidget(QWidget *parent = Q_NULLPTR) : ChartWidget(0, 3000, 0, 1000, parent) {};
    ~ChartWidget();

protected:
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseDoubleClickEvent(QMouseEvent *event);
    void mouseClickEvent(QMouseEvent *event);
    void wheelEvent(QWheelEvent *event);

signals:
    void signalMouseEvent(int eventId, QMouseEvent *event);
    void signalWheelEvent(QWheelEvent *event);

public:
    // void showGuideSeries(const QPointF&point, const QList<QPointF>& points_list);
    // void updateGuideSeries();
    void addSeriesLine(QXYSeries *series);
    void loadDefaultRange();
    float xRange();
    float yRange();

    void changeDefaultX(float min, float max);
    void changeDefaultY(float min, float max);

    double x_min() {return xMin;};
    double x_max() {return xMax;};
    double y_min() {return yMin;};
    double y_max() {return yMax;};

private:
    // QScatterSeries* tipSeries = nullptr;
    // QSplineSeries* xGuideSeries = nullptr;    //鼠标悬浮位置点的x轴辅助线
    // QSplineSeries* yGuideSeries = nullptr;    //鼠标悬浮位置点的y轴辅助线
    QValueAxis* axisX = nullptr;
    QValueAxis* axisY = nullptr;

    bool isPressed = false;
    QPoint lastPoint;
    QGraphicsSimpleTextItem* curPosItem = nullptr;
    QGraphicsSimpleTextItem* linePosItem = nullptr;

    qreal xMin;
    qreal xMax;
    qreal yMin;
    qreal yMax;

    QVector<int> getAxisRanges();
    void saveAxisRange();
};

#endif // CHARTWIDGET_H
