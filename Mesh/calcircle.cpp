#include "calcircle.h"
#include <algorithm>
#include <cmath>


std::vector<float> CalCircle::getPoints() const
{
    return points;
}

void CalCircle::setPoints(const std::vector<float> &newPoints)
{
    points = newPoints;
}

void CalCircle::addPoints(float newPoint) {
    // Check if newPoint is different from any point in points
    for (float point : this->points) {
        if (std::fabs(newPoint - point) < std::numeric_limits<float>::epsilon()) {
            // newPoint is the same as an existing point, so don't add it
            return;
        }
    }

    // newPoint is different from all existing points, so add it
    this->points.push_back(newPoint);
}


//return the vector that has already add N items in
std::vector<float> CalCircle::addNPointsEvenly(int N) {

    std::sort(this->points.begin(), this->points.end());

    int numExistingPoints = points.size();
    std::vector<float> newPoints;

    // Calculate angle increment for new points
    float angleIncrement = 2 * M_PI / N;

    // Starting angle for adding new points
    float startAngle = points[0];

    // Current angle for adding new points
    float currentAngle = startAngle;

    // Index of next existing point to use
    int nextExistingPointIndex = 0;

    // Iterate over new points
    for (int i = 0; i < N; i++) {
        // If we have passed the next existing point, increment the index
        if (currentAngle > points[nextExistingPointIndex]) {
            nextExistingPointIndex++;
            // If we have reached the end of the existing points, wrap around to the beginning
            if (nextExistingPointIndex >= numExistingPoints) {
                nextExistingPointIndex = 0;
            }
        }

        // Calculate distance to next existing point
        float distanceToNextPoint = points[nextExistingPointIndex] - currentAngle;
        if (distanceToNextPoint < 0) {
            distanceToNextPoint += 2 * M_PI;
        }

        // If the distance to the next point is greater than the angle increment,
        // add a new point at the incremented angle
        if (distanceToNextPoint >= angleIncrement) {
            newPoints.push_back(currentAngle + angleIncrement / 2);
        }
        // If the distance to the next point is less than the angle increment,
        // add a new point halfway between the current point and the next point
        else {
            float halfDistanceToNextPoint = distanceToNextPoint / 2;
            float newPointAngle = currentAngle + halfDistanceToNextPoint;
            if (newPointAngle >= 2 * M_PI) {
                newPointAngle -= 2 * M_PI;
            }
            newPoints.push_back(newPointAngle);
        }

        // Update current angle for next iteration
        currentAngle += angleIncrement;
        if (currentAngle >= 2 * M_PI) {
            currentAngle -= 2 * M_PI;
        }
    }

    // Insert new points into existing points vector
    for (int i = 0; i < N; i++) {
        points.push_back(newPoints[i]);
    }
    points.assign(newPoints.begin(), newPoints.end());

    return this->points;
}


float CalCircle::getX() const
{
    return x;
}

float CalCircle::getY() const
{
    return y;
}

float CalCircle::getR() const
{
    return r;
}

Point CalCircle::findFirstPoint() const
{
    float arctan = this->points.front();
    Point point {static_cast<float>(cos(arctan)), static_cast<float>(sin(arctan))};
    return point;
}

std::vector<Point> CalCircle::getPointsbyPoint() const
{
    std::vector<Point> circlePoints;
    for (const auto& angle : points)
    {
        float _x = this->x + r * std::cos(angle);
        float _y = this->y + r * std::sin(angle);
        circlePoints.emplace_back(Point{_x, _y});
    }
    return circlePoints;
}


CalCircle::CalCircle(float x,float y,float r)
{
    this->x = x;
    this->y = y;
    this->r = r;
    this->addPoints(-M_PI);
    this->addPoints(M_PI);
}
