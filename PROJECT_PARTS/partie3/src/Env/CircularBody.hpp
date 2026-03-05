/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Utility/Vec2d.hpp>
#include <SFML/Graphics.hpp>
#include <Utility/Utility.hpp>


class CircularBody
{
public:

    /*!
     * \brief getters for radius and center
     * \return radius, center
     */
    virtual Vec2d getCenter() const = 0;
    virtual double getRadius() const = 0;

    //Purely in order to check if the implementation is correct
    void draw(sf::RenderTarget& targetWindow) const
    {
        auto circle(buildCircle(getCenter(), getRadius(), sf::Color(20,150,20,30)));
        targetWindow.draw(circle);
    }

    /*!
     * \brief Checks if two circular bodies are colliding
     * \param Another instance of CircularBody
     * \return True if the distance of the two centers is less or equal than the sum of the radii of the instances, false otherwise
     */
    bool isColliding(const CircularBody& other) const;

    /*!
     * \brief Checks if the distance from the Circular body to a point is less than a radius
     * \param a point Vec2d&
     * \return true if distance is less than radius false otherwise
     */
    bool isPointInside(const Vec2d& p) const;

private:
    // Vec2d center_;
    // double radius_;
};

/*!
 * \brief operator | checks collisions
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
