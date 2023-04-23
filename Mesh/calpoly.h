#ifndef CALPOLY_H
#define CALPOLY_H


#include <utility>
#include <vector>

#include "header.h"


class CalPoly
{

private:
    double x;  //
    double y;
    std::vector< Point > pointList;

public:
    CalPoly(double x, double y);
    void AddDirectedLine(Point nextPoint);
    std::vector<Point > getPointList() const;
    void AddPointBFThis(int position, Point addPoint);
    double getX() const;
    double getY() const;
    Point findFirstPoint() const;
};

#endif // CALPOLY_H
