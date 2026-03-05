#include <Env/Entity.hpp>
#include <Random/Random.hpp>
#include <Application.hpp>
#include <iostream>


Entity::Entity(Vec2d position, double energy) :
    CircularBody(), position(position), angle(uniform(0.0, TAU)), age(sf::Time::Zero), energy(energy), cagePtr(nullptr) {}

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

Cage* Entity::getCagePtr()
{
    return cagePtr;
}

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

Angle Entity::getAngle()
{
    return angle;
}

void Entity::drawOn(sf::RenderTarget& targetWindow) const
{
    // If I don't initialize enityTexture and directly use getTexture, the texture doesn't get retrieved..
    sf::Texture entityTexture = getTexture();
    // This doesn't work : sf::Sprite entitySprite = buildSprite(position, getSpriteSize(), getTexture(), angle / DEG_TO_RAD);

    sf::Sprite entitySprite = buildSprite(position, getSpriteSize(), entityTexture, angle / DEG_TO_RAD);
    targetWindow.draw(entitySprite);
    draw(targetWindow);

    if(isDebugOn())
    {
        auto text = buildText(to_nice_string(energy), position, getAppFont(),
                              getAppConfig().default_debug_text_size, sf::Color::Blue, 0);
        targetWindow.draw(text);
    }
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

Vec2d Entity::getHeading()
{
    return Vec2d::fromAngle(angle);
}


void Entity::setClosestPellet(Entity* closest){

    closestpellet = closest;
}

Entity* Entity::getClosestPellet() const{
    return closestpellet;
}

