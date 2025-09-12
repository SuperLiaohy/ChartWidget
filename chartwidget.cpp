#include "chartwidget.h"
#include <QWheelEvent>
ChartWidget::ChartWidget(qreal x_min, qreal x_max, qreal y_min, qreal y_max, QWidget *parent) : QChartView(parent) {


    // xGuideSeries = new QSplineSeries(this);
    // yGuideSeries = new QSplineSeries(this);
    // tipSeries =  new QScatterSeries();                      // 创建一个散点数据集对象,用于显示
    // tipSeries->setMarkerShape(QScatterSeries::MarkerShapeCircle);  // 设置绘制的散点的样式为圆
    // tipSeries->setMarkerSize(10);
    //创建坐标轴
    axisX = new QValueAxis(this);
    axisX->setRange(x_min, x_max);
    axisX->setTickCount(5);
    // axisX->setLabelsAngle(-90);      //坐标刻度文字显示角度

    axisY = new QValueAxis(this);
    axisY->setRange(y_min, y_max);
    axisY->setTickCount(10);


    QChart *chart = new QChart();

    setChart(chart);
    chart->addAxis(axisX,Qt::AlignBottom);
    chart->addAxis(axisY,Qt::AlignLeft);

    // chart->addSeries(tipSeries);
    // chart->addSeries(xGuideSeries);
    // chart->addSeries(yGuideSeries);

    // xGuideSeries->attachAxis(axisX);
    // yGuideSeries->attachAxis(axisX);
    // tipSeries->attachAxis(axisX);

    // xGuideSeries->attachAxis(axisY);
    // yGuideSeries->attachAxis(axisY);
    // tipSeries->attachAxis(axisY);

    // chart->legend()->markers()[0]->setVisible(false);
    // chart->legend()->markers()[1]->setVisible(false);
    // chart->legend()->markers()[2]->setVisible(false);

    curPosItem = new QGraphicsSimpleTextItem(chart);
    curPosItem->setZValue(5);
    curPosItem->setPos(100, 60);
    curPosItem->show();

    linePosItem = new QGraphicsSimpleTextItem(chart);
    linePosItem->setZValue(5);
    linePosItem->setPos(300, 60);
    linePosItem->show();

    setRenderHint(QPainter::Antialiasing);  //除锯齿
    saveAxisRange();
}

ChartWidget::~ChartWidget() {

}

void ChartWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        lastPoint = event->pos();
        isPressed = true;

    }

    QChartView::mousePressEvent(event);
}

void ChartWidget::mouseMoveEvent(QMouseEvent *event) {
    // updateGuideSeries();

    const QPoint curPos = event->pos();
    QPointF curVal = this->chart()->mapToValue(QPointF(curPos));
    QString coordStr = QString("X = %1, Y = %2").arg(curVal.x()).arg(curVal.y());
    curPosItem->setText(coordStr);

    // if (tipSeries->points().size()>0) {
    //     const QPointF& linePos = tipSeries->points()[0];
    //     QString lineStr = QString("X = %1, Y = %2").arg(linePos.x()).arg(linePos.y());
    //     linePosItem->setText(lineStr);
    // }

    if (isPressed)
    {
        QPoint offset = curPos - lastPoint;
        lastPoint = curPos;
        this->chart()->scroll(-offset.x(), offset.y());
    }
    QChartView::mouseMoveEvent(event);
}

void ChartWidget::mouseReleaseEvent(QMouseEvent *event) {
    isPressed = false;
    if (event->button() == Qt::RightButton) {
        loadDefaultRange();
    }
    QChartView::mouseReleaseEvent(event);
}

void ChartWidget::mouseDoubleClickEvent(QMouseEvent *event) {
    QChartView::mouseDoubleClickEvent(event);
}

void ChartWidget::wheelEvent(QWheelEvent *event) {
    const QPointF curPos = event->position();
    QPointF curVal = this->chart()->mapToValue(QPointF(curPos));
    const double factor = 1.5; //缩放比例
    if (event->modifiers() & Qt::ControlModifier) {
        //Y轴
        const double yMin = axisY->min();
        const double yMax = axisY->max();
        const double yCentral = curVal.y();

        double bottomOffset;
        double topOffset;
        if (event->angleDelta().y() > 0) {
            //放大
            bottomOffset = 1.0 / factor * (yCentral - yMin);
            topOffset = 1.0 / factor * (yMax - yCentral);
        } else {
            //缩小
            bottomOffset = 1.0 * factor * (yCentral - yMin);
            topOffset = 1.0 * factor * (yMax - yCentral);
        }

        axisY->setRange(yCentral - bottomOffset, yCentral + topOffset);
    } else {
        //X轴
        const double xMin = axisX->min();
        const double xMax = axisX->max();
        const double xCentral = curVal.x();

        double leftOffset;
        double rightOffset;
        if (event->angleDelta().y() > 0) {
            //放大
            leftOffset = 1.0 / factor * (xCentral - xMin);
            rightOffset = 1.0 / factor * (xMax - xCentral);
        } else {
            //缩小
            leftOffset = 1.0 * factor * (xCentral - xMin);
            rightOffset = 1.0 * factor * (xMax - xCentral);
        }
        axisX->setRange(xCentral - leftOffset, xCentral + rightOffset);
    }
    // updateGuideSeries();

    QChartView::wheelEvent(event);
}

// void ChartWidget::showGuideSeries(const QPointF &point, const QList<QPointF> &points_list) {
//     auto x = (point.x());
//     auto error = (axisX->max()-axisX->min())*0.005;
//     // if (error < 1) error = 1;
//     for (int index = 0; index < points_list.size(); ++index) {
//         if (fabs(points_list.x() - x) < error) {

//         }
//     }
//     for (const auto& item : points_list) {
//         if (fabs(item.x() - x) < error) {
//             QToolTip::showText(QCursor::pos(), QString("(%1,%2)").arg(item.x()).arg(item.y()));
//             // tipSeries->replace({item});
//             // updateGuideSeries();
//             break;
//         }
//     }
// }

// void ChartWidget::updateGuideSeries() {
//     if (tipSeries->points().size() > 0) {
//         QVector<int> axisRanges = getAxisRanges();
//         QVector<QPointF> xGuideList, yGuideList;
//         int tempX = tipSeries->points()[0].x();
//         int tempY = tipSeries->points()[0].y();
//         xGuideList.append(QPointF(tempX, axisRanges[2]));
//         xGuideList.append(QPointF(tempX, tempY));
//         yGuideList.append(QPointF(axisRanges[0], tempY));
//         yGuideList.append(QPointF(tempX, tempY));
//         xGuideSeries->replace(xGuideList);
//         yGuideSeries->replace(yGuideList);
//     }
// }

void ChartWidget::addSeriesLine(QXYSeries *series) {
    chart()->addSeries(series);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    // series->setUseOpenGL(true);
    // connect(series, &QSplineSeries::clicked, this, [this,series](const QPointF &point)mutable {
    //     showGuideSeries(point, series->points());
    // });
}

void ChartWidget::loadDefaultRange()
{
    axisX->setRange(xMin, xMax);
    axisY->setRange(yMin, yMax);
}

float ChartWidget::xRange()
{
    return axisX->max() - axisX->min();
}

float ChartWidget::yRange()
{
    return axisY->max() - axisY->min();
}

void ChartWidget::changeDefaultX(float min, float max)
{
    axisX->setRange(min,max);
    xMin = min;
    xMax = max;
}

void ChartWidget::changeDefaultY(float min, float max)
{
    axisX->setRange(min,max);
    yMin = min;
    yMax = max;
}



QVector<int> ChartWidget::getAxisRanges() {
    return {int(axisX->min()), int(axisX->max()), int(axisY->min()), int(axisY->max())};
}

void ChartWidget::saveAxisRange() {
    xMin = axisX->min();
    xMax = axisX->max();
    yMin = axisY->min();
    yMax = axisY->max();
}
