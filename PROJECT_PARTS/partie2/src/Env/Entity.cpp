#include <Env/Entity.hpp>
#include <Random/Random.hpp>
#include <Application.hpp>

Entity::Entity(Vec2d position, double energy) : position(position), angle(uniform(0.0, TAU)), age(sf::Time::Zero), energy(energy), cagePtr(nullptr) {}

sf::Time Entity::getLongevity() const
{
    sf::Time defaultLongevity = sf::seconds(10);
    return defaultLongevity;
}


// checks if entity is dead
bool Entity::hasDied() const
{
    if(energy < 0)
    {
        //for(int i(0); i <=15; ++i)
        //{
        //    std::cerr << "============================================================================================" << std::endl;
        //}

        std::cerr << "no energy left" << std::endl;
    }
    if(age > getLongevity())
    {
        //for(int i(0); i <=15; ++i)
        //{
        //    std::cerr << "============================================================================================" << std::endl;
        //}

        std::cerr << "too old" << std::endl;
    }
    return (energy < 0 || age > getLongevity());
}

// updates entity parameters (called at each cycle)
// is currently virtual --> override in hamster and pellets
void Entity::updateAge(sf::Time dt)
{
    age += dt;
    energy -= 0.1; // how much energy lost during 1 simulation cycle ?

    //std::cerr << "=====================================================================================" << std::endl;
    //std::cerr << "position : " << position.x() << " || dt : " << dt.asSeconds()
    //          << " || energy : " << energy << " || age : " << age.asSeconds()
    //          << " || longevity : " << getLongevity().asSeconds() << std::endl;
}

double Entity::getEnergy() const
{
    return energy;
}

void Entity::setEnergy(double newEnergy)
{
    energy = newEnergy;
}

Vec2d Entity::getPosition() const
{
    return position;
}

void Entity::drawOn(sf::RenderTarget& targetWindow) const
{
    // If I don't initialize enityTexture and directly use getTexture, the texture doesn't get retrieved :/
    sf::Texture entityTexture = getTexture();
    // Doesn't work : sf::Sprite entitySprite = buildSprite(position, getSpriteSize(), getTexture(), angle / DEG_TO_RAD);
    sf::Sprite entitySprite = buildSprite(position, getSpriteSize(), entityTexture, angle / DEG_TO_RAD);
    targetWindow.draw(entitySprite);

    if(isDebugOn())
    {
        // Vec2d new_position = Vec2d(position.x()+300, position.y()+300); // to have energy displayed to the side ?
        // getAppConfig().debug_text_color // default color (white ˙◠˙)

        auto text = buildText(to_nice_string(energy), position, getAppFont(),
                              getAppConfig().default_debug_text_size, sf::Color::Blue,
                              angle / DEG_TO_RAD);
        targetWindow.draw(text);
    }
}

void Entity::setPosition(Vec2d newPosition)
{
    position = newPosition;
}

sf::Time Entity::getAge() const
{
    return age;
}

void Entity::setAge(sf::Time newAge)
{
    age = newAge;
}

