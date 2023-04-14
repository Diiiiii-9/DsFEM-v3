#include "header.h"
#include "boundcondition.h"
#include "forcedialog.h"

#include <QGraphicsScene>
#include <QGraphicsView>


QVector<QString> _constraints;
QVector<QString> _force;

std::unordered_map<QPointF, int, QPointFHash> nodeIndices;

Bound::Bound(QObject *parent) : QObject(parent)
{

}

BoundCondition::BoundCondition() : currentBoundCondition(Bound::FixedConstraints)
{

//    // Get the position of selected point
//    QObject::connect(nodeSeries, &QXYSeries::clicked, nodeSeries, [&](const QPointF &point) {

//        int index = nodeSeries->points().indexOf(point.toPoint());

//        if (index != -1) {

//            QColor _color = Qt::black;

//            nodeSeries->deselectAllPoints();
//            nodeSeries->selectPoint(index);
//            m_selectedPointIndex = index;
//            m_selectedPointConfig = nodeSeries->pointConfiguration(index);
//            const QPointF selectedPoint(nodeSeries->at(index));

//            switch (currentBoundCondition) {
//            case Bound::HorizonConstraint:
//            {
//                HorizonConstraint *newBound = new HorizonConstraint();
//                newBound->writeBound(selectedPoint.x(), selectedPoint.y());
//                _color = newBound->color;
//                break;
//            }
//            case Bound::VerticalConstraint:
//            {
//                VerticalConstraint *newBound = new VerticalConstraint();
//                newBound->writeBound(selectedPoint.x(), selectedPoint.y());
//                _color = newBound->color;
//                break;
//            }
//            case Bound::FixedConstraints:
//            {
//                FixedConstraints *newBound = new FixedConstraints();
//                newBound->writeBound(selectedPoint.x(), selectedPoint.y());
//                _color = newBound->color;
//                break;
//            }
//            case Bound::PointForce:
//            {
//                PointForce *newBound = new PointForce();
//                newBound->writeBound(selectedPoint.x(), selectedPoint.y());
//                _color = newBound->color;
//                break;
//            }
//            case Bound::DistributedForce:
//            {
//                //_color = newBound->color;

//            }
//            default:
//                break;
//            }

//            //->setSelectedColor(_color);

//            PointConfigurations config = nodeSeries->pointConfiguration(index);
//            config[QXYSeries::PointConfiguration::Color] = _color;

////            QVariant colorVar = config[QXYSeries::PointConfiguration::Color];
////            QColor color = colorVar.isValid() ? _color : nodeSeries->color();


//        }
//    });



}

HorizonConstraint::HorizonConstraint(QObject *parent) : Bound(parent)
{
    this->currentBoundCondition = "HorizonConstraint";
}

VerticalConstraint::VerticalConstraint(QObject *parent) : Bound(parent) {
    this->currentBoundCondition = "VerticalConstraint";
}

FixedConstraints::FixedConstraints(QObject *parent) : Bound(parent) {
    this->currentBoundCondition = "FixedConstraints";
}

PointForce::PointForce(QObject *parent) : Bound(parent) {
    this->currentBoundCondition = "PointForce";
}

DistributedForce::DistributedForce(QObject *parent) : Bound(parent){
    this->currentBoundCondition = "DistributedForce";
}

QChartView *BoundCondition::meshPlot(QString filename)
{
    // Create a Qt widget to display the mesh
    QChartView *view = new QChartView();

       // Open the file for reading
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open file" << filename;
        return NULL;
    }

    // Read the nodes
    QVector<QPointF> nodes;
    int numNodes = 0;
    QTextStream in(&file);
    QString line = in.readLine();
    if (line.startsWith("NODES"))
    {
        QStringList parts = line.split(" ");
        numNodes = parts[1].toInt();
        for (int i = 0; i < numNodes; i++)
        {
            line = in.readLine();
            QStringList coords = line.split("\t");
            QPointF node(coords[0].toDouble(), coords[1].toDouble());
            nodes.append(node);
        }
    }


    for (int i = 0; i < nodes.size(); i++) {
        nodeIndices[nodes[i]] = i; // insert the node and its index into the map
    }

    // Read the triangles
    int numTriangles = 0;
    QVector<QPair<int, int>> edges;
    line = in.readLine();
    if (line.startsWith("TRIANGLES"))
    {
        QStringList parts = line.split(" ");
        numTriangles = parts[1].toInt();
        for (int i = 0; i < numTriangles; i++)
        {
            line = in.readLine();
            QStringList indices = line.split("\t");
            int i1 = indices[0].toInt();
            int i2 = indices[1].toInt();
            int i3 = indices[2].toInt();
            edges.append({i1, i2});
            edges.append({i2, i3});
            edges.append({i3, i1});
        }
    }

    // Create the line series for the edges
    QLineSeries* edgeSeries = new QLineSeries();
    for (auto edge : edges)
    {
        QPointF p1 = nodes[edge.first];
        QPointF p2 = nodes[edge.second];
        edgeSeries->append(p1.x(), p1.y());
        edgeSeries->append(p2.x(), p2.y());
        edgeSeries->append(QPointF(NAN, NAN)); // add a gap between segments
    }

    // Create the scatter series for the nodes
    nodeSeries = new QScatterSeries();
    nodeSeries->setMarkerSize(5);
    nodeSeries->setMarkerShape(QScatterSeries::MarkerShapeCircle);
    nodeSeries->setColor(Qt::black);
    for (auto node : nodes)
    {
        nodeSeries->append(node);
    }
    // Create the chart
    QChart* chart = new QChart();
    chart->addSeries(edgeSeries);
    chart->addSeries(nodeSeries);
    chart->createDefaultAxes();
    chart->legend()->hide();

    // Set the chart view properties
    view->setChart(chart);
    view->setRenderHint(QPainter::Antialiasing);


    return view;
}

//1 - movement in the x axis direction is prohibited
//2 - movement in the direction of the y axis is prohibited
//3 - it is forbidden to move in both x and y directions
void HorizonConstraint::writeBound(float x, float y) const
{
    QPointF nodeToFind(x, y); // the node you want to find

    auto it = nodeIndices.find(nodeToFind);
    if (it != nodeIndices.end()) {
        // the node was found
        int index = it->second;
        qDebug() << "Node index:" << index;
        QString _string = QString::number(index) + " 1";
        _constraints.push_back(_string);

    } else {
        // the node was not found
        qDebug() << "Node not found";
    }
}

void VerticalConstraint::writeBound(float x, float y) const
{
    QPointF nodeToFind(x, y); // the node you want to find

    auto it = nodeIndices.find(nodeToFind);
    if (it != nodeIndices.end()) {
        // the node was found
        int index = it->second;
        qDebug() << "Node index:" << index;
        QString _string = QString::number(index) + " 2";
        _constraints.push_back(_string);

    } else {
        // the node was not found
        qDebug() << "Node not found";
    }

}

void FixedConstraints::writeBound(float x, float y) const
{
    QPointF nodeToFind(x, y); // the node you want to find

    auto it = nodeIndices.find(nodeToFind);
    if (it != nodeIndices.end()) {
        // the node was found
        int index = it->second;
        qDebug() << "Node index:" << index;
        QString _string = QString::number(index) + " 3";
        _constraints.push_back(_string);

    } else {
        // the node was not found
        qDebug() << "Node not found";
    }

}

void PointForce::writeBound(float x, float y) const
{

    ForceDialog forceDialog;
    forceDialog.setModal(true);
    int reply = forceDialog.exec();

    if(reply != 1)
    {
        qDebug() << "error with void PointForce::writeBound(float x, float y) const";
        return;
    }

    float force_x = forceDialog.getForce_x();
    float force_y = forceDialog.getForce_y();

    QPointF nodeToFind(x, y); // the node you want to find

    auto it = nodeIndices.find(nodeToFind);
    if (it != nodeIndices.end()) {
        // the node was found
        int index = it->second;
        qDebug() << "Node index:" << index;
        QString _string = QString::number(index) + " " + QString::number(force_x) + " " + QString::number(force_y);
        _force.push_back(_string);
    } else {
        // the node was not found
        qDebug() << "Node not found";
    }

}

