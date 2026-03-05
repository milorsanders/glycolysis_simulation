#include <Env/Pellets.hpp>
#include <Application.hpp>


Pellets::Pellets(Vec2d position) : Entity(position, getAppConfig().food_initial_energy) {}
//

sf::Texture& Pellets::getTexture() const
{
    return getAppTexture(getAppConfig().food_texture);
}

double Pellets::getSpriteSize() const
{
    return getEnergy();
}

Quantity Pellets::provideEnergy(Quantity qte)
{
    // energy can't go below 0 !!!
    setEnergy(getEnergy() - qte);

    // qte has to be smaller if getenergy < qte !!!
    return qte;
}

void Pellets::update(sf::Time dt)
{
    setAge(getAge() + dt);

   /* std::cerr << "=====================================================================================" << std::endl;
    std::cerr << "position : " << getPosition().x() << " || dt : " << dt.asSeconds()
              << " || energy : " << getEnergy() << " || age : " << getAge().asSeconds()
              << " || longevity : " << getLongevity().asSeconds() << std::endl;*/
}


bool Pellets::canBeConfinedIn(Cage* cage) const
{
    if (cage->isPositionInside(getPosition())){
        return true;
    }
    else{
        return false;
    }
}

//! added
bool Pellets::typeofent() const
{
    return false;
}
//! added


bool Pellets::canConsume(Entity const* entity) const {
    return entity->consumableBy(this);
}

bool Pellets::consumableBy(Hamster  const* ) const {
    return true;
}
bool Pellets::consumableBy(Pellets const* ) const {
    return false;
}

bool Pellets::getTracked() const{
    return false;
}

