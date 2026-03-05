/*
 *  Glycolysis inhibition 2024
 *  @authors: 
 */

#pragma once
#include <Utility/Vec2d.hpp>

class CircularBody{

public:

    CircularBody(){};
    CircularBody(Vec2d c, double r)
        : center_(c),radius_(r)
    {}

    Vec2d getCenter() const;
    double getRadius() const;

    /*!
     * \brief  Checks if two circular bodies are colliding
     *
     * \param  Another instance of CircularBody
     * \return True if the distance of the two centers is less or equal than the sum of the radii of the instances, false otherwise
     */
    bool isColliding(const CircularBody& other) const;

    /*!
     * \brief  Checks if the distance from the can enter to a point is less than a radius
     * \param  a point Vec2d&
     * \return true if distance is less than radius false otherwise
     */
    bool isPointInside(const Vec2d& p) const;

private:
    Vec2d center_;
    double radius_;
};

/*!
 * \brief  operwatore | checks collisions
 * \param body1
 * \param body2
 * \return true if body2 is colliding with body1 false otherwise
 */
bool operator|(const CircularBody& body1, const CircularBody& body2);

/*!
 * \brief operator > checks if a point is inside the circle
 * \param body
 * \param point
 * \return true if distance from point less than radius false otherwise
 */
bool operator>(const CircularBody& body, const Vec2d& point);

//TO BE COMPLETED
