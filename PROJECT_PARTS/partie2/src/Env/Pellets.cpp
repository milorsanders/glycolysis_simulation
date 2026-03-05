#include <Env/Pellets.hpp>
#include <Application.hpp>

Pellets::Pellets(Vec2d position) : Entity(position, getAppConfig().food_initial_energy) {}

sf::Texture Pellets::getTexture() const
{
    sf::Texture texture = getAppTexture(getAppConfig().food_texture);
    return texture;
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

// updates entity parameters (called at each cycle)
// general update function
// is currently virtual --> override in hamster and pellets
void Pellets::updateAge(sf::Time dt)
{
    setAge(getAge() + dt);

    std::cerr << "=====================================================================================" << std::endl;
    std::cerr << "position : " << getPosition().x() << " || dt : " << dt.asSeconds()
              << " || energy : " << getEnergy() << " || age : " << getAge().asSeconds()
              << " || longevity : " << getLongevity().asSeconds() << std::endl;
}

