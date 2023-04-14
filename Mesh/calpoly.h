#ifndef CALPOLY_H
#define CALPOLY_H


#include <utility>
#include <vector>

#include "header.h"


class CalPoly
{

private:
    int x;  //
    int y;
    std::vector< Point > pointList;

public:
    CalPoly(int x, int y);
    void AddDirectedLine(Point nextPoint);
    std::vector<Point > getPointList() const;
    void AddPointBFThis(int position, Point addPoint);
    int getX() const;
    int getY() const;
    Point findFirstPoint() const;
};

#endif // CALPOLY_H
