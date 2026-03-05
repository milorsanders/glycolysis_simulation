/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Animal.hpp>


class Hamster : public Animal
{
public:
    Hamster(Vec2d position);

    virtual sf::Texture getTexture() const override;
    virtual double getSpriteSize() const override;
    virtual sf::Time getLongevity() const override;
    virtual void updateState() override;
    virtual bool canBeConfinedIn(Cage*) const override;
    virtual double getBaseEnergyConsumption() override;

    virtual bool canConsume(Entity const* ) const override;
    virtual bool consumableBy(Hamster  const* ) const override;
    virtual bool consumableBy(Pellets const* ) const override;

    virtual double mouthfulenergy() override;
    virtual double getBaseSpeed() const override;
    virtual double getMinSpeed() const override;

private:
    Entity* closestpellet = nullptr;
};
