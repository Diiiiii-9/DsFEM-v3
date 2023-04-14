#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QtCharts>
#include <QMouseEvent>
#include <QColorDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QPainter>
#include <QDebug>

#include <set>
#include <bits/stdc++.h>
#include <algorithm>
#include <vector>
#include <string>
#include <cmath>
#include <tuple>
#include <iostream>


#include "Model/paintwidget.h"
#include "Model/material.h"
#include "Model/circle.h"
#include "Model/line.h"
#include "Model/rect.h"
#include "Model/numtoplot.h"
//#include "Model/cgraph.h"

#include "Mesh/meshdialog.h"
#include "Mesh/boundary.h"
#include "Mesh/cal.h"

extern "C"
{
    #include "Mesh/tmesh/include/tmesh/mesh.h"
}

#include "Job/boundcondition.h"
#include "Job/job.h"



//极小值
#define epsilon 1e-6
#define PI 3.14159265

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    paintWidget = new PaintWidget(this);
    bound = new BoundCondition();

    _label = new QLabel(this);
    ui->statusbar->addWidget(_label);
    /** Note: if you used the QMainWindow, you must both setMouseTracking true in QMainWindow class and centralWidget */
    setMouseTracking(true);
    ui->centralwidget->setMouseTracking(true);

    ui->verticalLayout_Model->addWidget(paintWidget);

    // 连接 MainWindow发出的changeCurrentShape信号与 paintWidget的setCurrentShape槽
    connect(this, SIGNAL(changeCurrentShape(Shape::Code)), paintWidget, SLOT(setCurrentShape(Shape::Code)));
    // 连接 MainWindow发出的changeBoundCondition信号与 bound的setCurrentBound槽
    connect(this, SIGNAL(changeBoundCondition(Bound::Code)), bound, SLOT(setCurrentBound(Bound::Code)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

//************************** Model Start *******************************

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    QString text;
    text = QString("X:%1 Y:%2").arg(event->pos().x()).arg(event->pos().y());
    /** Update the info text */
    _label->setText(text);
}

//Show material widget
void MainWindow::on_pushButton_Material_clicked()
{
    Material material;
    material.setModal(true);
    int reply = material.exec();

    //reply == 1 means dialog is accepted.
    if(reply == 1){
        density = material.getDensity();
        e_modulus = material.getE_modulus();
        poisson = material.getPoisson();
    }
    else{

    }

}


//Color picker
void MainWindow::on_pushButton_Color_clicked()
{
    QColor color = QColorDialog::getColor(Qt::white, this);
    QString msg = QString("r: %1, g: %2, b: %3").arg(QString::number(color.red()), QString::number(color.green()), QString::number(color.blue()));
    QMessageBox::information(NULL, "Selected color", msg);
}


void MainWindow::on_actionAbout_Qt_triggered()
{
    QMessageBox::aboutQt(this,"About Qt");
}


void MainWindow::on_actionAbout_me_triggered()
{
    QMessageBox::information(this,"About Diiiiii","learn more from Github: Diiiiii-9");
}

void MainWindow::on_toolButton_Rect_clicked()
{
    emit changeCurrentShape(Shape::Rect);
}

void MainWindow::on_toolButton_Circle_clicked()
{
    emit changeCurrentShape(Shape::Circle);
}


void MainWindow::on_toolButton_Line_clicked()
{
        emit changeCurrentShape(Shape::Line);
}


void MainWindow::on_actionNew_triggered()
{
    // 1. Ask if he need to save it
    QMessageBox::StandardButton reply = QMessageBox::question(this,
                                        "Save or not?", "Do you want to save the file?",
                                        QMessageBox::Yes | QMessageBox::No);
    if(reply == QMessageBox::Yes){
    // 2. Save the file
        on_actionSave_Model_triggered();

    }else{
    // 3. Don't save it
        qDebug() << "no save now";
    }

    // 4. Clear the list and update
    paintWidget->shapeList.clear();
    paintWidget->update();
}

void MainWindow::on_actionOpen_Model_triggered()
{
    // 1. 获取文件路径来打开文件，并检验文件是否打开。否则直接return
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), ".", tr("dat Files (*.dat)"));
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(NULL, tr("Warning"), tr("File not opened"));
        return;
    }

    // 2. 清空数据列表
    paintWidget->shapeList.clear();

    // 3. 创建一个QtextStream对象来操纵file
    QTextStream in(&file);

    // 4. 当QtextStream对象没有到末尾时，循环
    while (! in.atEnd())
    {
        // 4.1 取得文件中的shapeName, 存入s中
        QString s;
        in >> s;
        if (s == "")
            break;

        // 4.2 根据文件中shapeName的值，决定创建Shape的哪一种子对象。然后把newShape指向新创建的对象
        Shape * newShape = nullptr;
        if (s == "Circle")
            newShape = new Circle(this->paintWidget);
        else if (s == "Rect")
            newShape = new Rect(this->paintWidget);
        else if (s == "Line")
            newShape = new Line(this->paintWidget);
        else
            QMessageBox::critical(this, "ERROR", "Something wrong with the file. Please check it twice.");

        // 4.3 获取文件中的四个坐标值，存入新创建的Shape的子对象中
        int sx, sy, ex, ey;
        in >> sx >> sy >> ex >> ey;
        newShape->setStart(QPoint(sx, sy));
        newShape->setEnd(QPoint(ex, ey));

        // 4.4 把创建好的Shape的子对象添加到数据列表中
        paintWidget->shapeList.append(newShape);
    }

    // 5. 刷新画布，显示出上一步添加的所有新数据。关闭文件
    paintWidget->update();
    file.close();
}

void MainWindow::on_actionSave_Model_triggered()
{
    // 1. 获取文件路径来打开文件，并检验文件是否打开。否则直接return
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"), ".", tr("dat Files (*.dat)"));
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(NULL, tr("Warning"), tr("File not saved!"));
        return;
    }

    // 2. 创建一个QtextStream对象来操纵file
    QTextStream out(&file);

    // 3. 通过循环，把数据列表中的每一个Shape对象的各项属性都写入文件中。关闭文件
    foreach (Shape *shape, paintWidget->shapeList)    {
        // windows下换行是\r\n，unix下换行是\n，如果在行末只添加\n, 在windows下用记事本打开此文件时会丢失换行符，所以在行末添加\r\n
        out << shape->shapeName         << "\r\n"
            << shape->getStart().x()    << "\r\n"
            << shape->getStart().y()    << "\r\n"
            << shape->getEnd().x()      << "\r\n"
            << shape->getEnd().y()      << "\r\n";
    }
    file.close();
}

void MainWindow::on_actionDelete_triggered()
{
    paintWidget->shapeList.clear();
    paintWidget->update();
}

void MainWindow::on_pushButton_InputData_clicked()
{
    NumToPlot numtoplot;
    numtoplot.setModal(true);
    int reply = numtoplot.exec();

    // 1. If reply == 1.
    if(reply)
    {
        // 1. 获取文件路径来打开文件，并检验文件是否打开。否则直接return
        QString fileName = "numToPlot_in.txt";
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(NULL, tr("Warning"), tr("File not opened"));
            return;
        }

        // 2. 可以不用清空数据列表
        //paintWidget->shapeList.clear();

        // 3. 创建一个QtextStream对象来操纵file
        QTextStream in(&file);

        // 4. 当QtextStream对象没有到末尾时，循环
        while (! in.atEnd())
        {
            // 4.1 取得文件中的shapeName, 存入s中
            QString s;
            in >> s;
            if (s == "")
                break;

            // 4.2 根据文件中shapeName的值，决定创建Shape的哪一种子对象。然后把newShape指向新创建的对象
            Shape * newShape = nullptr;
            if (s == "Circle")
                newShape = new Circle(this->paintWidget);
            else if (s == "Rect")
                newShape = new Rect(this->paintWidget);
            else if (s == "Line")
                newShape = new Line(this->paintWidget);
            else
                QMessageBox::critical(this, "ERROR", "Something wrong with the file. Please check it twice.");

            // 4.3 获取文件中的四个坐标值，存入新创建的Shape的子对象中
            int sx, sy, ex, ey;
            in >> sx >> sy >> ex >> ey;
            newShape->setStart(QPoint(sx, sy));
            newShape->setEnd(QPoint(ex, ey));

            // 4.4 把创建好的Shape的子对象添加到数据列表中
            paintWidget->shapeList.append(newShape);
        }

        // 5. 刷新画布，显示出上一步添加的所有新数据。关闭文件
        paintWidget->update();
        file.close();
    }
}

//determine if a piont is on line segement
bool MainWindow::isPointOnLine(Point start, Point end, Point point)
{
    int crossproduct = (point.y- start.y) * (end.x - start.x) - (point.x - start.x) * (end.y - start.y);

    // compare versus epsilon for floating point values, or != 0 if using integers
    if (abs(crossproduct) > epsilon)
        return false;

    int dotproduct = (point.x - start.x) * (end.x - start.x) + (point.y - start.y)*(end.y - start.y);
    if (dotproduct < 0)
        return false;

    int squaredlengthba = (end.x - start.x)*(end.x - start.x) + (end.y - start.y)*(end.y - start.y);
    if (dotproduct > squaredlengthba)
        return false;

    return true;
}

//Check if the model is correct
// Too hard to identify
void MainWindow::on_pushButton_runModel_clicked()
{

    //to determine if the point is the start point
    bool firstPoint = true;
    pair<int, int> tmpPair;
    CalPoly *newOne;
    CalCircle *newCircle;


    // 1. store all point info (Line)
    foreach (Shape *shape, paintWidget->shapeList) {
        QPoint start = shape->getStart();
        QPoint end = shape->getEnd();

        if(shape->shapeName == "Line")
        {
            //no the first point
            if(!firstPoint)
            {
                //new starter
                if(tmpPair != make_pair(start.x(),start.y()))
                {
                    polyPointVector.push_back(*newOne);
                    firstPoint = true;
                }
                else
                {
                    Point point {end.x(),end.y()};
                    newOne->AddDirectedLine(point);
                    tmpPair = make_pair(end.x(),end.y());
                    continue;
                }

            }

            //for those first point of the poly
            newOne = new CalPoly(start.x(),start.y());
            Point _point {start.x(),start.y()};
            newOne->AddDirectedLine(_point);
            tmpPair = make_pair(end.x(),end.y());
            firstPoint = false;

        }
        else if(shape->shapeName == "Rect")
        {

            int sx, sy, ex, ey;

            sx = start.x();
            sy = start.y();
            ex = end.x();
            ey = end.y();

            newOne = new CalPoly(start.x(),start.y());
            Point point1 {sx,sy};
            Point point2 {sx,ey};
            Point point3 {ex,ey};
            Point point4 {ex,sy};
            newOne->AddDirectedLine(point1);
            newOne->AddDirectedLine(point2);
            newOne->AddDirectedLine(point3);
            newOne->AddDirectedLine(point4);
            polyPointVector.push_back(*newOne);

        }
        else if(shape->shapeName == "Circle")
        {
            int r = sqrt(pow(start.x()-end.x(), 2) + pow(start.y()-end.y(), 2));
            newCircle = new CalCircle(start.x(),start.y(),r);
            circlePointVector.push_back(*newCircle);
        }
        else
        {
            QMessageBox::critical(this,"ERROR","wrong with modeling");
        }

    }

}




//************************** Mesh Start *******************************
//special mesh point
void MainWindow::on_pushButton_nodeSetting_clicked()
{
    MeshDialog meshdialog;
    meshdialog.setModal(true);
    int reply = meshdialog.exec();

    vector<Point> point_Vec;

    //if yes
    if(reply == 1)
    {
        // 1. 获取文件路径来打开文件，并检验文件是否打开。否则直接return
        QString fileName = "in_node.txt";
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(NULL, tr("Warning"), tr("File not opened"));
            return;
        }

        // 2. 创建一个QtextStream对象来操纵file
        QTextStream in(&file);

        // 3. 当QtextStream对象没有到末尾时，循环
        while (!in.atEnd())
        {
            QString line = in.readLine();
            QStringList parts = line.split(" ");
            if (parts.size() < 2) {
                qWarning("Invalid line: %s", qPrintable(line));
                continue;
            }
            bool ok1, ok2;
            int x = parts.at(0).toInt(&ok1);
            int y = parts.at(1).toInt(&ok2);
            if (!ok1 || !ok2) {
                qWarning("Failed to parse line: %s", qPrintable(line));
                continue;
            }

            Point point {x,y};

            point_Vec.push_back(point);
        }

        vector<Point>::iterator itPoint;
        vector<CalCircle>::iterator itCircle;
        vector<CalPoly>::iterator itPoly;

        for(itPoint = point_Vec.begin(); itPoint < point_Vec.end(); itPoint++)
        {

            bool findShape = false;



            // 1. If Circle
            for(itCircle = circlePointVector.begin(); itCircle < circlePointVector.end() && !findShape; itCircle++)
            {
                int length = sqrt(pow(itCircle->getX()-itPoint->x, 2) + pow(itCircle->getY()-itPoint->y, 2));

                //point is on this circle
                if(abs(itCircle->getR() - length) < epsilon)
                {
                    //add points to the list
                    double tan = (itCircle->getX()-itPoint->x) / (itCircle->getY()-itPoint->y);
                    double arctan;
                    if(itPoint->x - itCircle->getX() == 0)
                    {
                        if(itPoint->y - itCircle->getY() > 0)
                            arctan = PI/2;
                        else
                            arctan = -PI/2;
                    }
                    else if(itPoint->x - itCircle->getX() > 0)
                        arctan = atan(tan);
                    else
                    {
                        if(itPoint->y - itCircle->getY() > 0)
                            arctan = PI + atan(tan);
                        else
                            arctan = -PI + atan(tan);

                    }

                    itCircle->addPoints(arctan);
                    findShape = true;
                }

            }

            // 1. If Line & Rect
            for(itPoly = polyPointVector.begin(); itPoly < polyPointVector.end() && !findShape; itPoly++)
            {
                std::vector<Point> polygon = itPoly->getPointList();

                const int n = polygon.size();

                for (int i = 0, j = n - 1; i < n; j = i++) {
                    const Point& p1 = polygon[j];
                    const Point& p2 = polygon[i];

                    Point tmpPoint = Point {itPoint->x, itPoint->y};

                    if (isPointOnLine(p1, p2, tmpPoint)) {
                        itPoly->AddPointBFThis(i, tmpPoint);
                        findShape = true;
                        break;
                    }
                }

            }

        }

        file.close();
    }

}

void writeBoundToFile(bool isReverse, int codeCounter, vector<Point> tmpPoint, int counter, double edgeRefine, QTextStream &out)
{
    if(!isReverse)
    {
        for (int i = 0; i < tmpPoint.size()-1; ++i) {
            out << codeCounter + i << ", " << codeCounter + i+1 << ", " << counter << ", " << edgeRefine << "\r\n";
        }

        out << codeCounter + tmpPoint.size()-1 << ", " << codeCounter << ", " << counter << ", " << edgeRefine << "\r\n";

    }
    else
    {
        for (int i = tmpPoint.size()-1; i > 0 ; --i) {
            out << codeCounter + i << ", " << codeCounter + i-1 << ", " << counter << ", " << edgeRefine << "\r\n";
        }

        out << codeCounter << ", "<< codeCounter + tmpPoint.size()-1   << ", " << counter << ", " << edgeRefine << "\r\n";
    }


}

void MainWindow::writeToMeshFile()
{
    // 1. 获取文件路径来打开文件，并检验文件是否打开。否则直接return
    QString fileName = "mesh_file.para";
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(NULL, tr("Warning"), tr("File not saved!"));
        return;
    }

    // 2. 创建一个QtextStream对象来操纵file
    QTextStream out(&file);

    //******************************* Mesh ***********************************

    double gloabalElementSize = ui->elementSizeLineEdit->text().toDouble();
    int quadElement = 50;
    //Model can be within -10.0, -10.0, 1000.0, 1000.0
    QString boundingBox = "-10.0, -10.0, 1000.0, 1000.0";
    QString sizeFunc = ui->sizeFunctionLineEdit->text();


    out << "Global element size: " << gloabalElementSize << "\r\n"
        << "Number of quadtree elements: " << quadElement << "\r\n"
        << "Mesh bounding box: " << boundingBox << "\r\n";

    if(!sizeFunc.isEmpty())
        out << "Size function: " << sizeFunc << "\r\n";

    out << "\r\n";

    //******************************* Node ***********************************


    vector<Cal> calList;

    out << "Define nodes:" << "\r\n";

    //1. Line & Rect
    for (const CalPoly &poly : polyPointVector) {

        vector<Point> points = poly.getPointList();

        for (Point point : points) {
            out << point.x << ", " << point.y << "\r\n";
        }

        Cal *cal = new Cal();
        cal->setPointsList(points);
        calList.push_back(*cal);

    }
    //2. Circle
    for (CalCircle circle : circlePointVector) {
//        Point centre = circle.getCentre();
        int r = circle.getR();

        int numOfCir = 2*PI*r / quadElement;
        vector<double> points = circle.addNPointsEvenly(numOfCir);

        for (double point : points) {
            out << cos(point) << ", " << sin(point) << "\r\n";
        }

        Cal *cal = new Cal();
        cal->setPointsList(circle.getPointsbyPoint());
        calList.push_back(*cal);

    }

    out << "End nodes" << "\r\n\r\n";

    //****************************** BOUNDARIES *********************************

    vector<Boundary> boundaryVector;
    vector<Point> judgePoints;  //store the whole thing

    //1. create judge point
    for(const Cal &cal : calList)
    {
        judgePoints.push_back(cal.findFirstPoint());
    }

//    for (CalPoly poly : polyPsointVector) {
//        judgePoints.push_back(poly.findFirstPoint());
//    }
//    for (CalCircle circle : circlePointVector) {
//        judgePoints.push_back(circle.findFirstPoint());
//    }

    int InterBCount = 0;
    int ExterBCount = 0;


    for (const Cal &cal : calList) {

        vector<Point> _judgePoints = judgePoints;

        vector<Point> points = cal.getPointsList();

        Point _point = points.front();

        for (int i = 0; i < _judgePoints.size(); ++i) {
            Point point = _judgePoints.at(i);
            if(_point.x == point.x && _point.y == point.y){
                _judgePoints.erase(_judgePoints.begin()+i);
                break;
            }
        }

        Boundary *bound = new Boundary(points);

        /*
         * 0--- no interior either exterior
         * 1--- interior
         * 2--- exterior
         */
        int flag = bound->boundCondition(_judgePoints);

        if(flag == 1)
            InterBCount++;
        else if(flag == 2)
            ExterBCount++;
        else
            cout << "error with bound" << endl;

        boundaryVector.push_back(*bound);

    }

    // make sure there's only one exterior boundary
    assert(ExterBCount == 1);

    int incnt = 0;
    int counter = 0;
    int codeCounter = 0;

    double edgeRefine = ui->edgeRefinementLineEdit->text().toDouble();

    for (const Boundary &bound : boundaryVector) {
        assert(incnt <= InterBCount);
        vector<Point> tmpPoint = bound.getPoly();
        int direc = bound.getBound_direction();

        if(bound.getIsExter())
        {
            out << "Define exterior boundary: 1" << "\r\n";

            if(direc == 1)
                writeBoundToFile(true, codeCounter, tmpPoint, counter, edgeRefine, out);
            else if(direc == 2)
                writeBoundToFile(false, codeCounter, tmpPoint, counter, edgeRefine, out);
            else
                cout << "error with exterior boundary" << endl;

            out << "End exterior boundary" << "\r\n";

            codeCounter += tmpPoint.size();

        }
        else
        {

            out << "Define interior boundary: " << incnt+1 << "\r\n";

            if(direc == 1)  //clockwise
                writeBoundToFile(false, codeCounter, tmpPoint, counter, edgeRefine, out);
            else if(direc == 2) //counter-clockwise
                writeBoundToFile(true, codeCounter, tmpPoint, counter, edgeRefine, out);
            else
                cout << "error with interior boundary" << endl;

            out << "End interior boundary" << "\r\n";

            codeCounter += tmpPoint.size();
            incnt++;
        }

        out << "\r\n";

        counter++;

    }

    file.close();
}

//********************************* Mesh data *************************************



std::tuple<QVector<QPointF>, Boundaries, std::map<int, Edges>, Edges, Triangles> MainWindow::read_meshdata(QString mesh_file, bool read_front)
{
//    /*
//    Function to read the raw mesh data
//    */
//    QVector<QPointF> nodes;
//    Boundaries boundaries;
//    std::map<int, Edges> bdry_marker;
//    Edges front_edges;
//    Triangles tris;

//    QFile file(mesh_file);
//    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
//        return std::make_tuple(nodes, boundaries, bdry_marker, front_edges, tris);

//    QTextStream in(&file);
//    QString line;

//    // Filter out comments
//    while (!in.atEnd()) {
//        line = in.readLine();
//        QStringList parts = line.split(' ');
//        QString identifier = parts.at(0);
//        if (identifier == ">")
//            continue;

//        if (identifier == "POINTS") {
//            int n_nodes = parts.at(1).toInt();
//            nodes.resize(n_nodes);
//            for (int i = 0; i < n_nodes; i++) {
//                line = in.readLine();
//                QStringList node_parts = line.split('\t');
//                double x = node_parts.at(1).toDouble();
//                double y = node_parts.at(2).toDouble();
//                nodes[i] = QPointF(x, y);
//            }
//        } else if (identifier == "BOUNDARY") {
//            int boundary = parts.at(1).toInt();
//            int n_bdry_edges = parts.at(2).toInt();
//            Edges edges;
//            boundaries[boundary] = edges;
//            for (int i = 0; i < n_bdry_edges; i++) {
//                line = in.readLine();
//                QStringList edge_parts = line.split('\t');
//                int node1 = edge_parts.at(1).toInt();
//                int node2 = edge_parts.at(2).toInt();
//                int marker = edge_parts.at(3).toInt();
//                edges.push_back(std::make_pair(node1, node2));
//                if (bdry_marker.find(marker) != bdry_marker.end())
//                    bdry_marker[marker].push_back(std::make_pair(node1, node2));
//                else
//                    bdry_marker[marker] = Edges{std::make_pair(node1, node2)};
//            }
//        } else if (identifier == "FRONT_EDGES" && read_front) {
//            int n_front_edges = parts.at(1).toInt();
//            front_edges.resize(n_front_edges);
//            for (int i = 0; i < n_front_edges; i++) {
//                line = in.readLine();
//                QStringList edge_parts = line.split('\t');
//                int node1 = edge_parts.at(1).toInt();
//                int node2 = edge_parts.at(2).toInt();
//                front_edges[i] = std::make_pair(node1, node2);
//            }
//        } else if (identifier == "TRIANGLES") {
//            int n_tris = parts.at(1).toInt();
//            tris.resize(n_tris);
//            for (int i = 0; i < n_tris; i++) {
//                line = in.readLine();
//                QStringList tri_parts = line.split('\t');
//                int node1 = tri_parts.at(1).toInt();
//                int node2 = tri_parts.at(2).toInt();
//                int node3 = tri_parts.at(3).toInt();
//                tris[i] = std::make_tuple(node1,node2,node3);
//            }
//        }

//    }


//    int i_plts = 0;
//    for (int step = tris.size(); step > int(tris.size() - 1 - i_plts); step--) {
//        QWidget* widget = ui->widget_mesh;
//        QVBoxLayout* layout = new QVBoxLayout(widget);
//        QGraphicsScene* scene = new QGraphicsScene(widget);
//        QGraphicsView* view = new QGraphicsView(widget);
//        view->setScene(scene);
//        view->setRenderHint(QPainter::Antialiasing);
//        view->setFixedSize(800, 400);
//        layout->addWidget(view);
//        widget->setLayout(layout);

//        if (step == int(tris.size())) {
//            for (auto e : front_edges) {
//                QPen pen(Qt::red);
//                pen.setWidth(1);
//                QLineF line(nodes.at(e.first), nodes.at(e.second));
//                scene->addLine(line, pen);
//            }
//        }


//        QList<QPolygonF> tri_polygons;
//        for (int i_tri = 0; i_tri < int(tris.size()); ++i_tri) {
//            const Triangle tri = tris[i_tri];
//            QPolygonF tri_polygon;
//            tri_polygon.append(nodes.at(get<0>(tri)));
//            tri_polygon.append(nodes.at(get<1>(tri)));
//            tri_polygon.append(nodes.at(get<2>(tri)));

//            tri_polygons << tri_polygon;

//            QBrush TRI_BRUSH(Qt::blue);
//            QPen TRI_PEN(Qt::blue);
//            scene->addPolygon(tri_polygon, TRI_PEN, TRI_BRUSH);
//        }

//        view->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio);
//        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
//        view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

//        QString export_path = "out";

//        QString fig_path;
//        if (i_plts > 0) {
//            fig_path = export_path + "_" + QString::number(tris.size() - step);
//        }
//        else {
//            fig_path = export_path;
//        }

//        if (!fig_path.endsWith(".png")) {
//            fig_path += ".png";
//        }

//        qDebug() << "Exporting" << fig_path;
//        widget->grab().save(fig_path, "PNG", 280);
//        qDebug() << "Done";
//        delete widget;
//    }


}


//********************************* Mesh data *************************************




void MainWindow::on_pushButton_runMesh_clicked()
{

    this->writeToMeshFile();

    //QString test_fileName = "test.para";

    QString fileName = "mesh_file.para";

    QByteArray array = fileName.toLocal8Bit();
    char* buffer = array.data();
    mesh(buffer);

    // use script to show picture

    QProcess *process = new QProcess(this);

    QStringList args;
    args << "mesh_outpy.txt" << "meshplot.png";
    QString scriptPath = QDir::currentPath() + "/plot_mesh.py";
    int reply = process->execute("python", QStringList() << scriptPath << args);
//    args << scriptPath <<"mesh_outpy.txt" << "meshplot.png";
//    process->start("python", args);
//********************************************************************
//    QStringList args;
//    args << "mesh_outpy.txt" << "meshplot.png";
//    process->execute("./dist/plot_mesh.exe", args);
//********************************************************************
//    process->start("C:\\Users\\Diiiiii\\AppData\\Local\\Programs\\Python\\Python310\\python.exe", args);
//    int reply = process->execute(string);

    if (!process->waitForFinished()) {
        // Handle error
        qDebug() << "error with process picture";
    }

    QByteArray outputData = process->readAllStandardOutput();
    qDebug() << outputData; // Print the output data to the console

    // Create a new ResizablePixmapLabel and set the pixmap
    ResizablePixmapLabel *label = new ResizablePixmapLabel(this);
    QPixmap pixmap("meshplot.png");
    label->setPixmap(pixmap);

    // Add the label to the layout
    ui->horizontalLayout_mesh->addWidget(label);

    //label->show();

    // show nodes and lines on Job widget
    QString out_filename = "mesh_output.txt";

    QChartView *view = bound->meshPlot(out_filename);

    ui->horizontalLayout_job->addWidget(view);




}




void MainWindow::on_toolButton_fix_clicked()
{
    emit changeBoundCondition(Bound::FixedConstraints);
}


void MainWindow::on_toolButton_UpDown_clicked()
{
    emit changeBoundCondition(Bound::VerticalConstraint);
}


void MainWindow::on_toolButton_LeftRight_clicked()
{
    emit changeBoundCondition(Bound::HorizonConstraint);
}

void MainWindow::on_pushButton_point_clicked()
{
    emit changeBoundCondition(Bound::PointForce);
}


void MainWindow::on_pushButton_distribute_clicked()
{
    emit changeBoundCondition(Bound::DistributedForce);
}


void MainWindow::on_tabWidget_currentChanged(int index)
{
    QMessageBox msgBox;
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setText("Are you sure you want to switch tabs?");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Cancel);
    int reply = msgBox.exec();
    if (reply == QMessageBox::Cancel) {
        ui->tabWidget->setCurrentIndex(this->previousIndex);
    } else {
        this->previousIndex = index;
    }
}

