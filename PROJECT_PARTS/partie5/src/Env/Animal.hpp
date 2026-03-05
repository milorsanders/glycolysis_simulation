/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <Types.hpp>
//#include <Env/Organ.hpp>
#include <Env/Entity.hpp>

class Organ;
// 4 problems :
/// why is organ not in constructor? --> try now
/// inclusions..?
/// keep hamsters when adding and removing cages
/// why does hamster turn so slowly in other version

class Animal : public Entity
{
public:
    Animal(Vec2d position, double energy, double speed);
    virtual ~Animal();

    // update and draw functions
    virtual void update(sf::Time dt) override;
    void Feeding();
    void absorbing();
    void drawOrgan(sf::RenderTarget& target);
    void updateOrgan();

    virtual void updateState() = 0;

    // move functions
    virtual void move(sf::Time dt);
    virtual void move(const Vec2d& force, sf::Time dt);
    Vec2d force();

    // various getters
    Vec2d getSpeedVector() const;
    Angle getNewRotation() const;
    double getMaxSpeed() const;
    AnimalState getState() const;

    virtual bool getTracked() const override;

    virtual double getBaseEnergyConsumption() const = 0;
    virtual double mouthfulenergy() const = 0;
    virtual double getMinSpeed() const = 0;
    virtual double getBaseSpeed() const = 0;

    // various setters
    void setState(enum AnimalState st8);
    void setSpeed(double);
    void setTracked(bool Tracked);

    // utilities and others
    bool outsideCage(Vec2d position) const;
    bool isSatiated() const;

    virtual DrawingPriority getDepth() const override;
    virtual bool typeofent() const override;

protected:
    void transplant(Organ*);

private:
    AnimalState state;
    double speed;
    sf::Time counter;
    Organ* animalOrgan/* = new Organ(true)*/; // shouldn't this be in the constructor?
    bool tracked = false;
};

