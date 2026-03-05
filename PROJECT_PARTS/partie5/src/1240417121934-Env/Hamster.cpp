#include <Env/Hamster.hpp>
#include <Application.hpp>


Hamster::Hamster(Vec2d position) : Animal(position, getAppConfig().hamster_energy_initial, getAppConfig().hamster_max_speed) {}

sf::Texture& Hamster::getTexture() const
{
    //sf::Texture texture = getAppTexture(getAppConfig().hamster_texture_brown);
    //return texture;
    return getAppTexture(getAppConfig().hamster_texture_brown);
}

double Hamster::getSpriteSize() const
{
    return getAppConfig().hamster_size;
}

sf::Time Hamster::getLongevity() const
{
    return getAppConfig().hamster_longevity;
}

void Hamster::updateState()
{
    //if there is a pellet in the cage
    if(getClosestPellet())
    {
        /// other ways of checking collisions between a hamster and a pellet
        // bool isonpellet(isColliding(*getClosestPellet()));
        // bool isonpellet(getClosestPellet()->isPointInside(getCenter()));
        bool isonpellet(isPointInside(getClosestPellet()->getCenter()));

        //and the hamster is not satiated and it is not feeding on a pellet if it is not in collision with the pellet
        if ((!isSatiated())&&(!isonpellet)&&(getState()!=FEEDING))
        {
            //the state is set to targeting food
            setState(TARGETING_FOOD);
        }
        //if it is not satiated and not feeding and is in contact with the pelle
        else if ((!isSatiated())&&(isonpellet)&&(getState()!=FEEDING))
        {
            //we set the sate to feedinf
            setState(FEEDING);
        }
        //if it is not satiated and is feeding and is in contact with the pellet
        else if ((!isSatiated())&&(isonpellet)&&(getState()==FEEDING))
        {
            //remains feeding --> should the hamster continue feeding if though it ate enough?
            setState(FEEDING);
        }
        //otherwise we reset the speed to the original speed of wandering and let it wander
        else
        {
            setSpeed(getAppConfig().hamster_max_speed);
            setState(WANDERING);
        }
    }
    //if there is no pellet it keeps on living its life normally as if there wasnt a pellet
    else
    {
        setSpeed(getAppConfig().hamster_max_speed);
        setState(WANDERING);
    }
}

bool Hamster::canBeConfinedIn(Cage* cage) const
{
    if ((cage->isPositionInside(getPosition()))&&(cage->isEmpty()))
    {
        return true;
    }
    else
    {
        return false;
    }
}

double Hamster::getBaseEnergyConsumption() const
{
    return getAppConfig().hamster_energy_loss_factor;
}

bool Hamster::canConsume(Entity const* entity) const
{
    return entity->consumableBy(this);
}

bool Hamster::consumableBy(Hamster  const* ) const
{
    return false;
}

bool Hamster::consumableBy(Pellets const* ) const
{
    return false;
}

double Hamster::mouthfulenergy() const
{
    return getAppConfig().hamster_energy_bite;
}

double Hamster::getBaseSpeed() const
{
    return getAppConfig().hamster_max_speed;
}

double Hamster::getMinSpeed() const
{
    return getBaseSpeed()/5;
}

