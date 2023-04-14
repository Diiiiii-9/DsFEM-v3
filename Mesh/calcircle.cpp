#include "calcircle.h"
#include <algorithm>
#include <cmath>

#define PI 3.14159265


bool compareByLength(const Interval &a, const Interval &b)
{
    return a.length < b.length;
}

bool compareByPoint(const Interval &a, const Interval &b)
{
    assert(a.pointBetween.first < a.pointBetween.second);
    assert(b.pointBetween.first < b.pointBetween.second);

    return a.pointBetween.first < b.pointBetween.first;
}


std::vector<double> CalCircle::getPoints() const
{
    return points;
}

void CalCircle::setPoints(const std::vector<double> &newPoints)
{
    points = newPoints;
}

void CalCircle::addPoints(double newPoint)
{
    points.push_back(newPoint);
}

void CalCircle::iniPoint()
{
    for (int i = 0; i < int(points.size()-1); ++i) {

        Interval newInterv;
        newInterv.pointBetween = std::make_pair(points.at(i),points.at(i+1));
        newInterv.length = std::abs(points.at(i) - points.at(i+1));
        lengthVector.push_back(newInterv);
    }

}

//return the vector that has already add N items in
std::vector<double> CalCircle::addNPointsEvenly(int N)
{

    // 1. Insert points
    this->iniPoint();
    for (int i = 0; i < N; ++i) {

        sort(lengthVector.begin(), lengthVector.end(), compareByLength);


        Interval interv = lengthVector.back();
        double mid = (interv.pointBetween.first + interv.pointBetween.second) / 2;
        Interval leftOne = {
                            static_cast<double>(std::abs(mid-interv.pointBetween.first)),
                            std::make_pair(interv.pointBetween.first, mid)
        };
        Interval rightOne = {
                            static_cast<double>(std::abs(mid-interv.pointBetween.second)),
                            std::make_pair(mid, interv.pointBetween.second)
        };
        lengthVector.pop_back();

        lengthVector.push_back(leftOne);
        lengthVector.push_back(rightOne);


    }

    // 2. restore to vector points
    points.clear();

    sort(lengthVector.begin(), lengthVector.end(), compareByPoint);

    // maybe i have to make sure the n's second == n+1's first
    for (Interval interv : lengthVector) {
        points.push_back(interv.pointBetween.first);
    }

    return points;
}

int CalCircle::getX() const
{
    return x;
}

int CalCircle::getY() const
{
    return y;
}

int CalCircle::getR() const
{
    return r;
}

Point CalCircle::getCentre() const
{
    return centre;
}

Point CalCircle::findFirstPoint() const
{
    double arctan = this->points.front();
    Point point {static_cast<int>(cos(arctan)), static_cast<int>(sin(arctan))};
    return point;
}

std::vector<Point> CalCircle::getPointsbyPoint() const
{
    std::vector<Point> pointsList;
    for (double arctan : points) {
        Point point {static_cast<int>(cos(arctan)), static_cast<int>(sin(arctan))};
        pointsList.push_back(point);
    }

    pointsList.pop_back();
    return pointsList;
}

CalCircle::CalCircle(int x,int y,int r)
{
    this->x = x;
    this->y = y;
    this->r = r;
    this->addPoints(-PI);
    this->addPoints(PI);
}
