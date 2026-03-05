#include <Env/CircularBody.hpp>


/*
Vec2d CircularBody::getCenter() const
{
return getCenter();
}

double CircularBody::getRadius() const
{
return radius_;
}
*/
bool CircularBody::isColliding(const CircularBody& other) const
{
    return !(distance(getCenter(),other.getCenter())>(getRadius() + other.getRadius()));
}


bool CircularBody::isPointInside(const Vec2d& point) const
{
    return !(distance(getCenter(),point)>getRadius());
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

