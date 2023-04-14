#ifndef CALCIRCLE_H
#define CALCIRCLE_H

#include <cassert>
#include <vector>
#include "header.h"

typedef struct Interval
{
    double length;
    std::pair<double,double> pointBetween;
}Interval;

class CalCircle
{
private:
    int x;
    int y;
    int r;
    Point centre {x,y};
    std::vector<double> points;
    std::vector<Interval> lengthVector;
    void iniPoint();

public:
    CalCircle(int x,int y,int r);
    std::vector<double> getPoints() const;
    void setPoints(const std::vector<double > &newPoints);
    void addPoints(double newPoint);
    std::vector<double> addNPointsEvenly(int N);
    int getX() const;
    int getY() const;
    int getR() const;
    Point getCentre() const;
    Point findFirstPoint() const;
    std::vector<Point> getPointsbyPoint() const;


};

#endif // CALCIRCLE_H
