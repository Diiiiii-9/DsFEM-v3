#include "calpoly.h"
#include <utility>

std::vector<Point > CalPoly::getPointList() const
{
    return pointList;
}

double CalPoly::getX() const
{
    return x;
}

double CalPoly::getY() const
{
    return y;
}

Point CalPoly::findFirstPoint() const
{
    return pointList.front();
}

CalPoly::CalPoly(double x,double y)
{
    this->x = x;
    this->y = y;
    //x,y as the first pair
//    Point point {x,y};
//    pointList.push_back(point);
}

void CalPoly::AddDirectedLine(Point nextPoint)
{
    pointList.push_back(nextPoint);
}

void CalPoly::AddPointBFThis(int position, Point addPoint)
{
    pointList.insert(pointList.begin()+position, addPoint);
}

