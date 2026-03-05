/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Entity.hpp>

class Pellets : public Entity
{
public:
    Pellets(Vec2d position);
    virtual sf::Texture getTexture() const override;
    virtual double getSpriteSize() const override;
    Quantity provideEnergy(Quantity qte);
    virtual void updateAge(sf::Time dt) override; // should I make it *pure* virtual in entity?
private:
};


