
#ifndef BOUNDCONDITION_H
#define BOUNDCONDITION_H

#include <QString>
#include <QtCharts>

typedef QHash<QXYSeries::PointConfiguration, QVariant> PointConfigurations;

// Define the hash function for QPointF
struct QPointFHash {
    size_t operator()(const QPointF& p) const {
        return qHash(QPair<qreal, qreal>(p.x(), p.y()));
    }
};


class Bound : public QObject
{
    Q_OBJECT

public:

    enum Code {
        HorizonConstraint,
        VerticalConstraint,
        FixedConstraints,
        PointForce,
        DistributedForce
    };

    QString currentBoundCondition;

    explicit Bound(QObject *parent = 0);

    void virtual writeBound(float x, float y) const = 0;

protected:

};



class BoundCondition : public QObject
{

    Q_OBJECT

private:
    Bound::Code currentBoundCondition;

    QScatterSeries* nodeSeries;
    QMetaObject::Connection m_selectInitialPointConnection;
    int m_selectedPointIndex = -1;
    PointConfigurations m_selectedPointConfig;


public slots:
    void setCurrentBound(Bound::Code s) {
        if(s != currentBoundCondition)
            currentBoundCondition = s;
    }


public:

    BoundCondition();
    QChartView *meshPlot(QString filename);
};




class HorizonConstraint : public Bound
{

public:
    HorizonConstraint(QObject *parent = 0);
    void writeBound(float x, float y) const;
    QColor color = Qt::blue;
};

class VerticalConstraint : public Bound
{
public:
    VerticalConstraint(QObject *parent = 0);
    void writeBound(float x, float y) const;
    QColor color = Qt::red;
};

class FixedConstraints : public Bound
{
public:
    FixedConstraints(QObject *parent = 0);
    void writeBound(float x, float y) const;
    QColor color = Qt::green;
};

class PointForce : public Bound
{
public:
    PointForce(QObject *parent = 0);
    void writeBound(float x, float y) const;
    QColor color = Qt::cyan;
};

class DistributedForce : public Bound
{

public:
    DistributedForce(QObject *parent = 0);
    QColor color = Qt::cyan;

};

#endif // BOUNDCONDITION_H
