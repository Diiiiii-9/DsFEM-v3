#ifndef CALCIRCLE_H
#define CALCIRCLE_H

#include <cassert>
#include <vector>
#include "header.h"

//typedef struct Interval
//{
//    double length;
//    std::pair<double,double> pointBetween;
//}Interval;

class CalCircle
{
private:
    double x;
    double y;
    double r;
    std::vector<double> points;

public:
    CalCircle(double x,double y,double r);
    std::vector<double> getPoints() const;
    void setPoints(const std::vector<double > &newPoints);
    void addPoints(double newPoint);
    std::vector<double> addNPointsEvenly(int N);
    double getX() const;
    double getY() const;
    double getR() const;
    Point findFirstPoint() const;
    std::vector<Point> getPointsbyPoint() const;


};

#endif // CALCIRCLE_H
