#include <Env/Hamster.hpp>
#include <Application.hpp>

Hamster::Hamster(Vec2d position) : Animal(position, getAppConfig().hamster_energy_initial) {}

sf::Texture Hamster::getTexture() const
{
    sf::Texture texture = getAppTexture(getAppConfig().hamster_texture_brown);
    return texture;
}

double Hamster::getSpriteSize() const
{
    return getAppConfig().hamster_size;
}

sf::Time Hamster::getLongevity() const
{
    return getAppConfig().hamster_longevity;
}

// updates entity parameters (called at each cycle)
// is currently virtual --> override in hamster and pellets
void Hamster::updateAge(sf::Time dt)
{
    setAge(getAge() + dt);
    setEnergy(getEnergy() - 0.1); // how much energy lost during 1 simulation cycle ?

    /*std::cerr << "=====================================================================================" << std::endl;
    std::cerr << "position : " << getPosition().x() << " || dt : " << dt.asSeconds()
              << " || energy : " << getEnergy() << " || age : " << getAge().asSeconds()
              << " || longevity : " << getLongevity().asSeconds() << std::endl;
*/
}

