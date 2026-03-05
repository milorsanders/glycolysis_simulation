#include <Env/CircularBody.hpp>

Vec2d CircularBody::getCenter() const
{
    return center_;
}

double CircularBody::getRadius() const
{
    return radius_;
}

bool CircularBody::isColliding(const CircularBody& other) const
{
    // checks if distance between centers is <= sum of radii
    return (distance(center_,other.getCenter()) <= (radius_ + other.getRadius()));
}



bool CircularBody::isPointInside(const Vec2d& point) const
{
    // checks if distance between center and point is <= radius
    return (distance(center_,point) <= radius_);
}

bool operator|(const CircularBody& body1, const CircularBody& body2)
{
    return body1.isColliding(body2);
}

bool operator>(const CircularBody& body, const Vec2d& point)
{
    return body.isPointInside(point);
}

//TO BE COMPLETED
