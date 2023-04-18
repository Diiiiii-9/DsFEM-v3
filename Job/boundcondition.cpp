#include "boundcondition.h"
#include "forcedialog.h"

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QRect>


QVector<QString> _constraints;
QVector<QString> _force;


BoundCondition::BoundCondition(QWidget* parent) : QObject(parent)
{
    nodeSeries = new QScatterSeries();

    //view->setToolTip("X: %f, Y: %f");

    // Connect the pointHovered signal of the chart to a slot that updates the tooltip
    QObject::connect(nodeSeries, &QXYSeries::hovered, [=](const QPointF& point, bool state) {
        if (state) {
            // If the mouse is hovering over a point, update the tooltip to show its x and y values
            view->setToolTip(QString("X: %1, Y: %2").arg(point.x()).arg(point.y()));
        }
    });

    // Get the position of selected point
    QObject::connect(nodeSeries, &QXYSeries::clicked, nodeSeries, [&](const QPointF &point) {
        int index = nodeSeries->points().indexOf(point);
        qDebug() << "index " << index;

        qDebug() << "boundFlag " << boundFlag;
        switch (boundFlag) {
        case 3:
        {
            HorizonConstraint *newBound = new HorizonConstraint();
            newBound->writeBound(index);
//            nodeSeries->setSelectedColor(Qt::red);
            //qDebug() << nodeSeries->
//            _color = newBound->color;
            break;
        }
        case 2:
        {
            VerticalConstraint *newBound = new VerticalConstraint();
            newBound->writeBound(index);
//            nodeSeries->setSelectedColor(Qt::blue);
//            _color = newBound->color;
            break;
        }
        case 1:
        {
            FixedConstraints *newBound = new FixedConstraints();
            newBound->writeBound(index);
//            nodeSeries->setSelectedColor(Qt::green);
//            _color = newBound->color;
            break;
        }
        case 4:
        {
            PointForce *newBound = new PointForce();
            newBound->writeBound(index);
//            nodeSeries->setSelectedColor(Qt::white);
//            _color = newBound->color;
            break;
        }
        case 5:
        {
            //_color = newBound->color;

        }
        default:
            break;
        }



    });


    //****************************** box select **********************************
    // Create the rubber band object
    rubberBand = new QRubberBand(QRubberBand::Rectangle, view);
    rubberBand->setStyleSheet("QRubberBand { background-color: rgba(255, 255, 255, 128); }");

    // Install an event filter to handle mouse events
    view->setMouseTracking(true);

}



bool BoundCondition::eventFilter(QObject* obj, QEvent* event)
{
    //qDebug() << "Filter on";

    if (event->type() == QEvent::MouseButtonPress)
    {
        qDebug() << "MouseButtonPress";
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

        if (mouseEvent->button() == Qt::LeftButton)
        {
            // Start selection

//            selectionStartPoint = mouseEvent->pos();
            selectionStartPoint = view->mapFromGlobal(mouseEvent->globalPosition());
            rubberBand->setGeometry(QRect(selectionStartPoint.toPoint(), QSize()));
            rubberBand->show();
            return true;
        }
    }
    else if (event->type() == QEvent::MouseMove)
    {
//        qDebug() << "MouseMove";
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

        if (rubberBand->isVisible())
        {
            // Update selection
//            rubberBand->setGeometry(QRect(selectionStartPoint.toPoint(), mouseEvent->pos()).normalized());
            rubberBand->setGeometry(QRect(selectionStartPoint.toPoint(), view->mapFromGlobal(mouseEvent->globalPosition()).toPoint()).normalized());
            return true;
        }
    }
    else if (event->type() == QEvent::MouseButtonRelease)
    {
        qDebug() << "MouseButtonRelease";
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

        if (mouseEvent->button() == Qt::LeftButton)
        {
            // End selection
//            selectionEndPoint = mouseEvent->pos();
            selectionEndPoint = view->mapFromGlobal(mouseEvent->globalPosition());
            rubberBand->hide();

            qDebug() << selectionEndPoint;

            // Determine selection rectangle
//            QRect selectionRect = QRect(selectionStartPoint.toPoint(), selectionEndPoint.toPoint()).normalized();

//            // Iterate over all lines and check if they are contained within the selection rectangle
//            for (QLineSeries* lineSeries : lineVector)
//            {
//                QVector<QPointF> points = lineSeries->points();

//                // make sure there're 4 point every circle. [0-1-2-0]
//                assert(points.size() == 4);

//                for (int i = 0; i < points.size(); ++i) {
//                    int index1 = i;
//                    int index2 = (i + 1) % points.size();

//                    QPointF p1 = points[index1];
//                    QPointF p2 = points[index2];

//                    int i1 = nodeSeries->points().indexOf(p1);
//                    int i2 = nodeSeries->points().indexOf(p2);

//                    if (selectionRect.contains(p1.toPoint()) && selectionRect.contains(p2.toPoint()))
//                    {
//                        // The line is completely contained within the selection rectangle
//                        qreal length = QLineF(p1, p2).length();
//                        qDebug() << "Selected line with length:" << length << " and endpoint indices:" << i1 << i2;
//                    }

//                }

//            }

            return true;
        }
    }

    return QObject::eventFilter(obj, event);
}




HorizonConstraint::HorizonConstraint(QObject *parent)
{

}

VerticalConstraint::VerticalConstraint(QObject *parent)
{

}

FixedConstraints::FixedConstraints(QObject *parent)
{
}

PointForce::PointForce(QObject *parent)
{
}

DistributedForce::DistributedForce(QObject *parent)
{
}

ChartView *BoundCondition::meshPlot(QString filename)
{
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

    // Read the triangles
    int numTriangles = 0;
    line = in.readLine();

    if (line.startsWith("TRIANGLES"))
    {
        QStringList parts = line.split(" ");
        numTriangles = parts[1].toInt();

        for (int i = 0; i < numTriangles; i++)
        {
            QLineSeries* edgeSeries = new QLineSeries();

            line = in.readLine();
            QStringList indices = line.split("\t");
            int i1 = indices[0].toInt();
            int i2 = indices[1].toInt();
            int i3 = indices[2].toInt();

            edgeSeries->append(nodes[i1].x(), nodes[i1].y());
            edgeSeries->append(nodes[i2].x(), nodes[i2].y());
            edgeSeries->append(nodes[i3].x(), nodes[i3].y());
            edgeSeries->append(nodes[i1].x(), nodes[i1].y());

            lineVector.push_back(edgeSeries);
        }
    }

    nodeSeries->setMarkerSize(7);
    nodeSeries->setMarkerShape(QScatterSeries::MarkerShapeCircle);
    nodeSeries->setColor(Qt::black);
    for (auto node : nodes)
    {
        nodeSeries->append(node);
    }
    // Create the chart
    QChart* chart = new QChart();

    for (QLineSeries* lineSeries : lineVector) {
        chart->addSeries(lineSeries);
    }
    //chart->addSeries(edgeSeries);
    chart->addSeries(nodeSeries);
    chart->createDefaultAxes();
    chart->legend()->hide();

    // Set the chart margins to leave a blank space on the sides
//    QMargins margins(20, 20, 20, 20);
//    chart->setMargins(margins);

    // Set the chart view properties
    view->setChart(chart);
    view->setRenderHint(QPainter::Antialiasing);


    return view;
}

//1 - movement in the x axis direction is prohibited
//2 - movement in the direction of the y axis is prohibited
//3 - it is forbidden to move in both x and y directions
void HorizonConstraint::writeBound(int index) const
{
    // the node you want to find
    QString _string = QString::number(index) + " 1";
    _constraints.push_back(_string);
}

void VerticalConstraint::writeBound(int index) const
{
    QString _string = QString::number(index) + " 2";
    _constraints.push_back(_string);
}

void FixedConstraints::writeBound(int index) const
{
    QString _string = QString::number(index) + " 3";
    _constraints.push_back(_string);
}

void PointForce::writeBound(int index) const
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

    QString _string = QString::number(index) + " " + QString::number(force_x) + " " + QString::number(force_y);
    _force.push_back(_string);

}

