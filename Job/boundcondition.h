
#ifndef BOUNDCONDITION_H
#define BOUNDCONDITION_H

#include <QString>
#include <QtCharts>
#include <header.h>

typedef QHash<QXYSeries::PointConfiguration, QVariant> PointConfigurations;

// Define the hash function for QPointF
//struct QPointFHash {
//    size_t operator()(const QPointF& p) const {
//        return qHash(QPair<qreal, qreal>(p.x(), p.y()));
//    }
//};


class BoundCondition : public QObject
{

    Q_OBJECT

private:
    int boundFlag = 0;
    ChartView* view = new ChartView();
    QScatterSeries* nodeSeries;
    // Create a rubber band object for selecting
    QRubberBand *rubberBand;
    QPointF selectionStartPoint; // To store the starting point of selection
    QPointF selectionEndPoint; // To store the ending point of selection
    QVector<QLineSeries*> lineVector;

protected:
    // Handle mouse events in ChartView
    bool eventFilter(QObject* obj, QEvent* event) override;

public slots:
    void setCurrentBound(int s) {
        boundFlag = s;
    }

public:

    BoundCondition(QWidget *parent = 0);
    ChartView *meshPlot(QString filename);
};





class HorizonConstraint
{

public:
    HorizonConstraint(QObject *parent = 0);
    void writeBound(int index) const;
//    QColor color = Qt::blue;
};

class VerticalConstraint
{
public:
    VerticalConstraint(QObject *parent = 0);
    void writeBound(int index) const;
//    QColor color = Qt::red;
};

class FixedConstraints
{
public:
    FixedConstraints(QObject *parent = 0);
    void writeBound(int index) const;
//    QColor color = Qt::green;
};

class PointForce
{
public:
    PointForce(QObject *parent = 0);
    void writeBound(int index) const;
//    QColor color = Qt::cyan;
};

class DistributedForce
{

public:
    DistributedForce(QObject *parent = 0);
//    QColor color = Qt::cyan;

};

#endif // BOUNDCONDITION_H
