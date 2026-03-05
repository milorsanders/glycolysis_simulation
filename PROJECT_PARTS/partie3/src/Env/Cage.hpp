/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <Utility/Vec2d.hpp>


typedef std::pair <Vec2d, Vec2d> Wall; //bottom right corner, top left corner

class Cage
{
public:
    Cage(Vec2d center, double width = 300, double height = 300, double wallWidth = 10); // + initialise murs de cage

    void setWalls();

    Vec2d getCenter();
    double getWidth();
    double getHeight();
    double getWallWidth();

    double getLeftLimit(bool intern = false);
    double getRightLimit(bool intern = false);
    double getTopLimit(bool intern = false);
    double getBottomLimit(bool intern = false);

    void setCenter(const Vec2d& new_center);
    void setWidth(double newWidth);
    void setHeight(double newHeight);
    void setWallWidth(double newWallWidth);

    bool isPositionInside(const Vec2d& position);
    bool isPositionOnWall(const Vec2d& position);

    void draw(sf::RenderTarget& targetWindow);

    bool isEmpty();
    void addOccupant();
    void reset();

private:
    Vec2d center;
    double width;
    double height;
    std::array<Wall,4> Walls;
    double wallWidth;
    bool unoccupied = true;
};

