#include "calpoly.h"
#include <utility>

std::vector<Point > CalPoly::getPointList() const
{
    return pointList;
}

int CalPoly::getX() const
{
    return x;
}

int CalPoly::getY() const
{
    return y;
}

Point CalPoly::findFirstPoint() const
{
    return pointList.front();
}

CalPoly::CalPoly(int x,int y)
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

