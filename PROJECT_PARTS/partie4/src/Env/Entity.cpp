#include <Env/Entity.hpp>
#include <Random/Random.hpp>
#include <Application.hpp>
#include <iostream>
#include <Env/Hamster.hpp>
#include <Env/Pellets.hpp>

Entity::Entity(Vec2d position, double energy) : CircularBody(), position(position), angle(uniform(0.0, TAU)), age(sf::Time::Zero), energy(energy), cagePtr(nullptr) {}

sf::Time Entity::getLongevity() const
{
    sf::Time defaultLongevity = sf::seconds(10);
    return defaultLongevity;
}

Vec2d Entity::getCenter() const{
    return position;
}

double Entity::getRadius() const{
    return getSpriteSize()/2;
}

void Entity::setCagePtr(Cage* newCagePtr)
{
    cagePtr = newCagePtr;
}

Cage* Entity::getCagePtr() const
{
    return cagePtr;
}

// checks if entity is dead
bool Entity::hasDied() const
{
    return (energy < 0 || age > getLongevity());
}

double Entity::getEnergy() const
{
    return energy;
}

void Entity::setEnergy(double newEnergy)
{
    energy = newEnergy;
}

void Entity::setAngle(Angle newAngle)
{
    angle = newAngle;
}

Vec2d Entity::getPosition() const
{
    return position;
}

Angle Entity::getAngle() const
{
    return angle;
}

void Entity::drawOn(sf::RenderTarget& targetWindow) const
{
    // draws the sprite of entity
    targetWindow.draw(buildSprite(position, getSpriteSize(), getTexture(), angle / DEG_TO_RAD));

    Vec2d Heading(getHeading());

    // draws target when in target mode
    if(getTracked())
    {
        // Heading.rotate(2.1);
        Vec2d targetposition(getPosition() - 0.4 * getRadius() * Heading); //  Before : + 0.5 * getRadius() * Heading
        targetWindow.draw(buildSprite(targetposition, getSpriteSize()/3, getAppTexture(getAppConfig().entity_texture_tracked)));
    }
    // draws energy level when in debug mode
    if(isDebugOn())
    {
        targetWindow.draw(buildText(to_nice_string(energy), position + 0.2 * getRadius() * Heading, getAppFont(),
                                    getAppConfig().default_debug_text_size, sf::Color::Blue, 0));
    }

    // draws whole window
    draw(targetWindow);
}

void Entity::setPosition(Vec2d newPosition)
{
    position = newPosition;
}

sf::Time Entity::getAge() const
{
    return age;
}

void Entity::setAge(sf::Time newAge)
{
    age = newAge;
}

void Entity::adjustposition(Cage* box)
{
    double x(position.x()),y(position.y());
    auto topWall(box->getTopLimit(true));
    if (getPosition().y() - getRadius() < topWall)
    {
        y = topWall + getRadius() * 1.5;
    }
    auto leftWall(box->getLeftLimit(true));
    if (getPosition().x() - getRadius() < leftWall)
    {
        x = leftWall + getRadius() * 1.5;
    }
    auto bottomWall(box->getBottomLimit(true));
    if (getPosition().y() + getRadius() > bottomWall)
    {
        y = bottomWall - getRadius() * 1.5;
    }
    auto rightWall(box->getRightLimit(true));
    if (getPosition().x() + getRadius() > rightWall)
    {
        x = rightWall - getRadius() * 1.5;
    }
    setPosition({x,y});
}

Vec2d Entity::getHeading() const
{
    return Vec2d::fromAngle(angle);
}


void Entity::setClosestPellet(Entity* closest){

    closestpellet = closest;
}

Entity* Entity::getClosestPellet() const{
    return closestpellet;
}

