#include "calcircle.h"
#include <algorithm>
#include <cmath>

#define PI 3.14159265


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

//return the vector that has already add N items in
std::vector<double> CalCircle::addNPointsEvenly(int N)
{
    std::vector<double> newPoints;
    double angleIncrement = 2 * PI / N;
    double startAngle = -PI;
    double endAngle = PI - angleIncrement;
    if (!points.empty())
    {
        // if there are already some points in the circle,
        // sort them in ascending order of angle
        std::sort(points.begin(), points.end());
        startAngle = points.back();
        endAngle = points.front() - angleIncrement;
    }
    for (int i = 0; i < N; ++i)
    {
        double angle = startAngle + i * angleIncrement;
        if (angle > PI)
            angle -= 2 * PI;
        else if (angle < -PI)
            angle += 2 * PI;
        newPoints.push_back(angle);
    }
    // sort them in ascending order of angle
    std::sort(newPoints.begin(), newPoints.end());

    this->points = newPoints;

    return newPoints;
}

double CalCircle::getX() const
{
    return x;
}

double CalCircle::getY() const
{
    return y;
}

double CalCircle::getR() const
{
    return r;
}

Point CalCircle::findFirstPoint() const
{
    double arctan = this->points.front();
    Point point {cos(arctan), sin(arctan)};
    return point;
}

std::vector<Point> CalCircle::getPointsbyPoint() const
{
    std::vector<Point> circlePoints;
    for (const auto& angle : points)
    {
        double _x = this->x + r * std::cos(angle);
        double _y = this->y + r * std::sin(angle);
        circlePoints.emplace_back(Point{_x, _y});
    }
    return circlePoints;
}


CalCircle::CalCircle(double x,double y,double r)
{
    this->x = x;
    this->y = y;
    this->r = r;
    this->addPoints(-PI);
    this->addPoints(PI);
}
