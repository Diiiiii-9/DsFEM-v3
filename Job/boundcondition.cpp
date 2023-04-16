#include "boundcondition.h"
#include "forcedialog.h"

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QRect>


QVector<QString> _constraints;
QVector<QString> _force;


BoundCondition::BoundCondition()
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


    connect(view, &ChartView::mousePressEvent, this, &BoundCondition::mousePress);
    connect(view, &ChartView::mouseMoveEvent, this, &BoundCondition::mouseMove);
    connect(view, &ChartView::mouseReleaseEvent, this, &BoundCondition::mouseRelease);




}

void BoundCondition::mousePress(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // Save the starting point of the selection rectangle
        selectionStartPoint = event->pos();

        rubberBand->setGeometry(QRect(selectionStartPoint, QSize()));
        rubberBand->show();
    }
}

void BoundCondition::mouseMove(QMouseEvent *event)
{
    if (rubberBand->isVisible()) {
        // Update the size and position of the selection rectangle
        rubberBand->setGeometry(QRect(selectionStartPoint, event->pos()).normalized());
    }
}

void BoundCondition::mouseRelease(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        rubberBand->hide();

        // Get the rectangle that defines the selection
        QRectF selectionRect = view->chart()->mapToValue(rubberBand->geometry()).boundingRect();

        // Loop over all line series to find those that intersect with the selection
        for (QLineSeries *lineSeries : lineVector) {
            // Check if the line series intersects with the selection rectangle
            bool intersects = false;
            for (const QPointF &point : lineSeries->points()) {
                if (selectionRect.contains(point)) {
                    intersects = true;
                    break;
                }
            }
            if (intersects) {
                // Print the length and end points of the line series
                double length = 0.0;
                QPointF start, end;
                for (int i = 1; i < lineSeries->count(); i++) {
                    QPointF p1 = lineSeries->at(i - 1);
                    QPointF p2 = lineSeries->at(i);
                    length += QLineF(p1, p2).length();
                    start = p1;
                    end = p2;
                }
                qDebug() << "Selected line series has length" << length << "and end points" << start << end;
            }
        }
    }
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
//    QVector<QPair<int, int>> edges;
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
//            edges.append({i1, i2});
//            edges.append({i2, i3});
//            edges.append({i3, i1});

            edgeSeries->append(nodes[i1].x(), nodes[i1].y());
            edgeSeries->append(nodes[i2].x(), nodes[i2].y());
            edgeSeries->append(nodes[i3].x(), nodes[i3].y());
            edgeSeries->append(nodes[i1].x(), nodes[i1].y());

            lineVector.push_back(edgeSeries);
        }
    }

    // Create the line series for the edges
//    QLineSeries* edgeSeries = new QLineSeries();
//    for (auto edge : edges)
//    {
//        QPointF p1 = nodes[edge.first];
//        QPointF p2 = nodes[edge.second];
//        edgeSeries->append(p1.x(), p1.y());
//        edgeSeries->append(p2.x(), p2.y());
//        edgeSeries->append(QPointF(NAN, NAN)); // add a gap between segments
//    }

    // Create the scatter series for the nodes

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

