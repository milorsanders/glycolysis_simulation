/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <Utility/Vec2d.hpp>
#include <Utility/Utility.hpp>
#include <Env/Cage.hpp>
#include <Env/CircularBody.hpp>
#include <Interface/Drawable.hpp>
#include <Interface/Updatable.hpp>


class Hamster;
class Pellets;

class Entity: public CircularBody, public Drawable, public Updatable
{
public:
    // constructors/destrcutors
    Entity(Vec2d position, double energy);
    virtual ~Entity() = default;

    virtual Vec2d getCenter() const override;
    virtual double getRadius() const override;

    // getters
    virtual double getSpriteSize() const = 0;  // pure virtual
    double getEnergy() const;
    Vec2d getPosition() const;
    sf::Time getAge() const;
    virtual sf::Texture& getTexture() const = 0;  // pure virtual
    virtual sf::Time getLongevity() const;
    Cage* getCagePtr() const;
    Angle getAngle() const;

    // setters
    void setEnergy(double energy);
    void setAge(sf::Time newAge);
    void setPosition(Vec2d newPosition);
    void setAngle(Angle angle);
    void setCagePtr(Cage* newCagePtr);

    // update and display functions
    bool hasDied() const;
    void drawOn(sf::RenderTarget& targetWindow) const override;
    virtual void update(sf::Time dt) override = 0;
    virtual DrawingPriority getDepth() const override = 0;

    //This function allows to distinguish between a Hamster and a Pellet
    //When invoked on an instance of Hamster it returns true and on an instance
    //of Pellets returns false
    virtual bool typeofent() const = 0;
    virtual bool canBeConfinedIn(Cage*) const = 0;

    void adjustposition(Cage*);
    virtual Vec2d getHeading() const;

    //Part 3.3
    virtual bool canConsume(Entity const* ) const = 0;
    virtual bool consumableBy(Hamster  const* ) const = 0;
    virtual bool consumableBy(Pellets const* ) const = 0;

    /// part 4.1/4.2
    //sets nclosestpellet to a pointer the closest pellet if there is at least one in the cage or nullptr if there isnt one
    void setClosestPellet(Entity* );
    Entity* getClosestPellet() const;

    virtual bool getTracked() const = 0;

private:
    Vec2d position;
    Angle angle;
    sf::Time age;
    double energy;
    Cage* cagePtr;
    //This is a ptr to the closest pellet, it is by default a nullptr because we assume the cage is initially empty and for a pellet it is nullptr
    Entity* closestpellet = nullptr;
};




