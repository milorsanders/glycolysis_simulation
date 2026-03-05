/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Types.hpp>
#include <Env/Entity.hpp>


class Animal : public Entity
{
public:
    Animal(Vec2d position, double energy, double speed);

    // update functions
    virtual void update(sf::Time dt) override;
    virtual void updateState() = 0;
    virtual void move(sf::Time dt);
    virtual void move(const Vec2d& force, sf::Time dt);

    // various getters
    virtual double getBaseEnergyConsumption() = 0;
    Vec2d getSpeedVector();
    Angle getNewRotation() const;
    AnimalState getState() const;
    virtual double mouthfulenergy() = 0;
    double getMaxSpeed() const;
    virtual double getMinSpeed() const = 0;
    virtual double getBaseSpeed() const = 0;

    // various setters
    void setState(enum AnimalState st8);
    void setSpeed(double);

    // others
    void Feeding();
    Vec2d force();
    void absorbing();
    virtual DrawingPriority getDepth() const override
    {
        return DrawingPriority::ANIMAL_PRIORITY;
    }

    virtual bool typeofent() const override;
    bool outsideCage(Vec2d position);
    bool isSatiated() const;

private:
    // new
    AnimalState state;
    double speed;
    sf::Time counter;
};

