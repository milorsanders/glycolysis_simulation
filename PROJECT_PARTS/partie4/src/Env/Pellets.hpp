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
    virtual sf::Texture& getTexture() const override;
    virtual double getSpriteSize() const override;
    Quantity provideEnergy(Quantity qte);
    virtual void update(sf::Time dt) override;

    virtual bool canBeConfinedIn(Cage*) const override;

    virtual bool typeofent() const override;

    //Part 3.3
    virtual bool canConsume(Entity const* ) const override;
    virtual bool consumableBy(Hamster  const* ) const override;
    virtual bool consumableBy(Pellets const* ) const override;

    virtual DrawingPriority getDepth() const override {
        return DrawingPriority::FOOD_PRIORITY;
    }

    virtual bool getTracked() const override;
private:
};




