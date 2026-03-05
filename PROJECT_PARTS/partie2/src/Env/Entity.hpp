/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

// objets that evolve with time
#include <SFML/Graphics.hpp>
#include <Utility/Vec2d.hpp>
#include <Utility/Utility.hpp>
#include <Env/Cage.hpp>
#include <Env/CircularBody.hpp>
// make sprite an attribute? --> do we consider that each entity has a sprite?

//===== Entity =====
class Entity
{
public:
    // constructors/destrcutors
    Entity(Vec2d position, double energy);
    virtual ~Entity() = default;

    // getters
    virtual double getSpriteSize() const = 0;  // pure virtual
    double getEnergy() const;
    Vec2d getPosition() const;
    sf::Time getAge() const;
    virtual sf::Texture getTexture() const = 0;  // pure virtual
    virtual sf::Time getLongevity() const;

    // setters
    void setEnergy(double energy);
    void setAge(sf::Time newAge);
    void setPosition(Vec2d newPosition);

    // update and display functions
    virtual void updateAge(sf::Time dt); // should I make it *pure* virtual ?
    bool hasDied() const;
    void drawOn(sf::RenderTarget& targetWindow) const;

private:
    Vec2d position;
    Angle angle;
    sf::Time age;
    double energy;
    Cage* cagePtr;
};


