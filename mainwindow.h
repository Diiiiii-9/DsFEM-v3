#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "header.h"
#include "Mesh/calcircle.h"
#include "Mesh/calpoly.h"
#include "Job/boundcondition.h"
#include <QMainWindow>
#include <QLabel>
#include <Model/paintwidget.h>
#include <QMap>
#include <QList>
#include <QVariant>
#include <QXYSeries>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

typedef std::vector<std::pair<int, int>> Edges;
typedef std::map<int, Edges> Boundaries;
typedef std::vector<std::tuple<int, int, int>> Triangles;
typedef std::tuple<int, int, int> Triangle;



class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void changeCurrentShape(Shape::Code newShape);
    void changeBoundCondition(Bound::Code newBound);

private slots:
    void on_pushButton_Material_clicked();
    void on_pushButton_Color_clicked();
    void on_actionAbout_me_triggered();
    void on_actionAbout_Qt_triggered();

    void on_toolButton_Rect_clicked();
    void on_toolButton_Line_clicked();
    void on_toolButton_Circle_clicked();

    void on_actionNew_triggered();
    void on_actionOpen_Model_triggered();
    void on_actionSave_Model_triggered();
    void on_actionDelete_triggered();
    void on_pushButton_InputData_clicked();
    void on_pushButton_nodeSetting_clicked();
    void on_pushButton_runMesh_clicked();
    void on_pushButton_runModel_clicked();

    void on_toolButton_fix_clicked();

    void on_toolButton_UpDown_clicked();

    void on_toolButton_LeftRight_clicked();

    void on_pushButton_point_clicked();

    void on_pushButton_distribute_clicked();

    void on_tabWidget_currentChanged(int index);

private:
    const QMap<QString, QVariant> TRI_PATCH = {
        {"edgecolors", QList<QVariant>{"k"}},
        {"linewidths", 0.9},
        {"facecolors", QList<QVariant>{"w"}},
        {"joinstyle", "round"},
        {"capstyle", "round"},
        {"alpha", 1.0},
        {"cmap", "coolwarm"}
    };


    Ui::MainWindow *ui;
    PaintWidget *paintWidget;
    BoundCondition *bound;
    QLabel *_label;
    int previousIndex = 0;
    double density;
    double e_modulus;
    double poisson;
    std::vector<CalCircle> circlePointVector;   //to store circle
    std::vector<CalPoly> polyPointVector;       //to store line&rect
    bool isPointOnLine(Point start, Point end, Point point);
    void writeToMeshFile();
    void mouseMoveEvent(QMouseEvent *event);
    std::tuple<QVector<QPointF>, Boundaries, std::map<int, Edges>, Edges, Triangles> read_meshdata(QString mesh_file, bool read_front = false);

};


// Define a custom QLabel subclass that resizes the pixmap when the widget is resized
class ResizablePixmapLabel : public QLabel
{
public:
    ResizablePixmapLabel(QWidget *parent = nullptr) : QLabel(parent) {}

protected:
    // Override the resizeEvent() method to resize the pixmap
    void resizeEvent(QResizeEvent *event) override
    {
        QLabel::resizeEvent(event);
        if (!pixmap().isNull()) {
            setPixmap(pixmap().scaled(event->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    }
};


#endif // MAINWINDOW_H
