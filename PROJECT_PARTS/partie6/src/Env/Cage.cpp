#include <Utility/Vec2d.hpp>
#include <Application.hpp>
#include <Env/Cage.hpp>
#include <Utility/Utility.hpp>


//  Cage structure
//                         wall width
//                           /----/
//   _____________________________
//  |            0           |    |  /
//  |________________________|    |  ¦
//  |    |                   |    |  ¦
//  |    |      center       | 1  |  ¦
//  |    |         .         |    |  ¦ height
//  | 3  |                   |    |  ¦
//  |    |___________________|____|  ¦
//  |    |        2               |  ¦
//  |____|________________________|  /
//
//  \-----------------------------\
//              width

void Cage::setWalls()
{
    // top
    Walls[0].first = Vec2d(center.x() + width / 2.0 - wallWidth, center.y() - height / 2.0 + wallWidth);
    Walls[0].second = Vec2d(center.x() - width / 2.0 , center.y() - height / 2.0);

    // right
    Walls[1].first = Vec2d(center.x() + width / 2.0, center.y() + height / 2.0 - wallWidth);
    Walls[1].second = Vec2d(center.x() + width / 2.0 - wallWidth, center.y() - height / 2.0);

    // bottom
    Walls[2].first = Vec2d(center.x() + width / 2.0, center.y() + height / 2.0);
    Walls[2].second = Vec2d(center.x() - width / 2.0 + wallWidth, center.y() + height / 2.0 - wallWidth);

    // left
    Walls[3].first = Vec2d(center.x() - width / 2.0 + wallWidth, center.y() + height / 2.0);
    Walls[3].second = Vec2d(center.x() - width / 2.0, center.y() - height / 2.0 + wallWidth);
}

Cage::Cage(Vec2d center, double width, double height, double wallWidth) : center(center), width(width), height(height), wallWidth(wallWidth)
{
    setWalls();
}

Vec2d Cage::getCenter()
{
    return center;
}

double Cage::getWidth()
{
    return width;
}

double Cage::getHeight()
{
    return height;
}

double Cage::getWallWidth()
{
    return wallWidth;
}

double Cage::getLeftLimit(bool intern)
{
    if(intern)
    {
        return Walls[3].first.x();
    }
    else
    {
        return Walls[3].second.x();
    }
}

double Cage::getRightLimit(bool intern)
{
    if(intern)
    {
        return Walls[1].second.x();
    }
    else
    {
        return Walls[1].first.x();
    }
}

double Cage::getTopLimit(bool intern)
{
    if(intern)
    {
        return Walls[0].first.y();
    }
    else
    {
        return Walls[0].second.y();
    }
}

double Cage::getBottomLimit(bool intern)
{
    if(intern)
    {
        return Walls[2].second.y();
    }
    else
    {
        return Walls[2].first.y();
    }
}

void Cage::setCenter(const Vec2d& newCenter)
{
    center = newCenter;
}
void Cage::setWidth(double newWidth)
{
    width = newWidth;
}
void Cage::setHeight(double newHeight)
{
    height = newHeight;
}
void Cage::setWallWidth(double newWallWidth)
{
    wallWidth = newWallWidth;
}

bool Cage::isPositionInside(const Vec2d& position)
{
    //checks that the coordinates are within the limits of the cage (inside limit of the walls)
    return ((position.x() > getLeftLimit(true)) && (position.x() < getRightLimit(true)) && (position.y() > getTopLimit(true)) && (position.y() < getBottomLimit(true)));
}

bool Cage::isPositionOnWall(const Vec2d& position)
{
    //checks that the coordinates are within the limits of the cage (outside limit of the walls) and not inside
    return (!isPositionInside(position) && (position.x() > getLeftLimit()) && (position.x() < getRightLimit()) && (position.y() > getTopLimit()) && (position.y() < getBottomLimit()));
}

bool Cage::isEmpty(){
    return unoccupied;
}

void Cage::addOccupant(){
    unoccupied = false;
}

void Cage::reset(){
    unoccupied = true;
}


void Cage::drawOn(sf::RenderTarget& targetWindow) const
{
    sf::Texture& texture = getAppTexture(getAppConfig().simulation_lab_fence);

    Vec2d coordTopLeft0(Walls[0].second);
    Vec2d coordBottomRight0(Walls[0].first);

    Vec2d coordTopLeft1(Walls[1].second);
    Vec2d coordBottomRight1(Walls[1].first);

    Vec2d coordTopLeft2(Walls[2].second);
    Vec2d coordBottomRight2(Walls[2].first);

    Vec2d coordTopLeft3(Walls[3].second);
    Vec2d coordBottomRight3(Walls[3].first);

    sf::RectangleShape rectangle0 = buildRectangle(coordTopLeft0, coordBottomRight0, &texture);
    sf::RectangleShape rectangle1 = buildRectangle(coordTopLeft1, coordBottomRight1, &texture);
    sf::RectangleShape rectangle2 = buildRectangle(coordTopLeft2, coordBottomRight2, &texture);
    sf::RectangleShape rectangle3 = buildRectangle(coordTopLeft3, coordBottomRight3, &texture);

    targetWindow.draw(rectangle0);
    targetWindow.draw(rectangle1);
    targetWindow.draw(rectangle2);
    targetWindow.draw(rectangle3);
}



