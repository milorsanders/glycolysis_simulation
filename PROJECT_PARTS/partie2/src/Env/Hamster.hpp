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
    virtual void updateAge(sf::Time dt) override; // should I make it *pure* virtual in entity?
private:
};

