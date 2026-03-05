/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <Utility/Vec2d.hpp>
#include <Interface/Drawable.hpp>


typedef std::pair <Vec2d, Vec2d> Wall; //bottom right corner, top left corner

class Cage: public Drawable
{
public:
    Cage(Vec2d center, double width = 300, double height = 300, double wallWidth = 10); // + initialise murs de cage

    /*!
    * @brief Sets the four walls as a function of the arguments center, width, height, wallWidth as described in the handout
    */
    void setWalls();

    //various getters
    Vec2d getCenter();
    double getWidth();
    double getHeight();
    double getWallWidth();

    double getLeftLimit(bool intern = false);
    double getRightLimit(bool intern = false);
    double getTopLimit(bool intern = false);
    double getBottomLimit(bool intern = false);
    //

    /*!
    * @brief Checks if a given position is inside the cage boundaries (excluding walls).
    * @brief true If the position is inside the cage, else false.
    * @param position The position to check, as a Vec2d.
    */
    bool isPositionInside(const Vec2d& position);

    /*!
    * @brief Checks if a given position is on the walls
    * @brief true If the position is on the wall, else false
    * @param position The position to check, as a Vec2d.
    */
    bool isPositionOnWall(const Vec2d& position);

    /*!
    * @brief Draws the cage onto a given render target.
    * @param targetWindow The SFML render target to draw the cage onto.
    */
    virtual void drawOn(sf::RenderTarget& targetWindow) const;

    void setCenter(const Vec2d& new_center);
    void setWidth(double newWidth);
    void setHeight(double newHeight);
    void setWallWidth(double newWallWidth);

    /*!
    * @brief returns unoccupied
    * @brief true if empty else false
    */
    bool isEmpty();

    /*!
    * @brief sets unoccupied to false
    */
    void addOccupant();

    /*!
    * @brief sets unoccupied to true
    */
    void reset();

private:
    Vec2d center;
    double width;
    double height;
    std::array<Wall,4> Walls;
    double wallWidth;
    bool unoccupied = true;    
};

