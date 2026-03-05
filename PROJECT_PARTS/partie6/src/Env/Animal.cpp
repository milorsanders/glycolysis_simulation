#include <Random/Random.hpp>
#include <Env/Animal.hpp>
#include <Env/Entity.hpp>
#include <cmath>
#include <iostream>
#include <Application.hpp>
#include <Env/Organ.hpp>

void Animal::nextSubstance()
{
    animalOrgan->nextSubstance();
}

SubstanceId Animal::getCurrentSubst()
{
    return animalOrgan->getCurrentSubst();
}

void Animal::updateCurrentSubst(bool subtract)
{
    animalOrgan->updateCurrentSubst(subtract);
}

double Animal::getDelta(SubstanceId id)
{
    return animalOrgan->getDelta(id);
}

Animal::Animal(Vec2d position, double energy, double speed) :
    Entity(position, energy), state(WANDERING), speed(speed), counter(sf::Time::Zero)
{
    animalOrgan = new Organ(true);
}

Animal::~Animal()
{
    if(animalOrgan)
    {
        delete animalOrgan;
    }
}

void Animal::transplant(Organ* org)
{
    // check if the animal already has an organ
    if (animalOrgan != nullptr)
    {
        // if it does, delete the existing organ
        delete animalOrgan;
    }

    // assign the new organ
    animalOrgan = org;
}

// ============ update and state functions ============

void Animal::update(sf::Time dt)
{
    // updates age and state of entity
    setAge(getAge() + dt);
    updateState();
    setSpeed(getMaxSpeed());

    // accordingly updates animal according to state
    switch(state)
    {
    case TARGETING_FOOD:
        //setAngle((getClosestPellet()->getCenter()-getCenter()).angle());
        move(force(),dt);
        setEnergy(getEnergy() - getBaseEnergyConsumption() - getAppConfig().hamster_energy_loss_factor * getMaxSpeed() * dt.asSeconds());
        break;
    case FEEDING:
        // setAngle((getClosestPellet()->getCenter()-getCenter()).angle());
        setEnergy(getEnergy() - getBaseEnergyConsumption());
        Feeding();
        break;
    case WANDERING:
        move(dt);
        setEnergy(getEnergy() - getBaseEnergyConsumption() - getAppConfig().hamster_energy_loss_factor * getMaxSpeed() * dt.asSeconds());
        break;
    case IDLE:
        break;
    default:
        break;
    }
}

void Animal::Feeding()
{
    setAngle((getClosestPellet()->getCenter()-getCenter()).angle());
    absorbing();
    getClosestPellet()->setEnergy(getClosestPellet()->getEnergy()-mouthfulenergy());
}

void Animal::absorbing()
{
    setEnergy(getEnergy()+mouthfulenergy()*getAppConfig().animal_meal_retention);
}

void Animal::drawOrgan(sf::RenderTarget& target)
{
    animalOrgan->drawOn(target);
}

void Animal::updateOrgan()
{
    animalOrgan->update(sf::seconds(getAppConfig().simulation_fixed_step));
}


// ============ move functions ============
void Animal::move(sf::Time dt)
{
    Cage* cagePtr = getCagePtr();
    if(cagePtr != nullptr)
    {
        if(counter.asSeconds() > getAppConfig().animal_rotation_delay)
        {
            setAngle(getAngle() + getNewRotation());
            counter = sf::Time::Zero;
        }
        counter += dt;

        const double delta = dt.asSeconds();
        const Vec2d oldPosition = getPosition();
        const Vec2d newPosition = (oldPosition + delta * getSpeedVector());

        if(not outsideCage(newPosition))
        {
            setPosition(newPosition);
        }
        else
        {
            setAngle((-getHeading()).angle());
            setPosition(oldPosition + delta * getSpeedVector());
        }
    }
}

void Animal::move(const Vec2d& force, sf::Time dt)
{
    Vec2d accelaration(force/getAppConfig().hamster_mass);
    Vec2d new_velocity(getSpeedVector()+accelaration*dt.asSeconds());
    if (new_velocity.length()>getAppConfig().hamster_max_speed)
    {
        new_velocity = new_velocity.normalised()*getAppConfig().hamster_max_speed;
    }
    if (new_velocity.length()>0)
    {
        setAngle(new_velocity.angle());
    }

    Vec2d newPosition(getPosition()+new_velocity*dt.asSeconds());

    if(not outsideCage(newPosition))
    {
        setPosition(newPosition);
    }
    else
    {
        setAngle((-new_velocity).angle());
        move(force,dt);
    }
}

Vec2d Animal::force()
{
    Vec2d toTarget(getClosestPellet()->getCenter()-getCenter());
    if (!isEqual(toTarget.length(),0))
    {
        speed = std::min(toTarget.length()/0.3,getAppConfig().hamster_max_speed);
        Vec2d Vtarget(toTarget.normalised()*speed);

        return (Vtarget - getSpeedVector());
    }
    else
    {
        return {0,0};
    }
}


//============ various getters ============

Vec2d Animal::getSpeedVector() const
{
    Vec2d heading = getHeading();
    return speed * (heading);
}

Angle Animal::getNewRotation() const
{
    return (DEG_TO_RAD * piecewise_linear
            ({ -180, -100, -55, -25, -10, 0, 10, 25, 55, 100, 180},
             {0.0000,0.0000,0.0005,0.0010,0.0050,0.9870,0.0050,0.0010,0.0005,0.0000,0.0000}));
}

// gets speed animal should be in
double Animal::getMaxSpeed() const
{
    if(getEnergy() < getAppConfig().animal_min_energy)
    {
        return getMinSpeed(); // getMinSpeed is a pure virtual
    }
    else
    {
        return getBaseSpeed(); // getBaseSpeed is a pure virtual
    }
}

AnimalState Animal::getState() const
{
    return state;
}


// ============ various setters ============

void Animal::setState(enum AnimalState st8)
{
    state = st8;
}

void Animal::setSpeed(double newspeed)
{
    speed = newspeed;
}

void Animal::setTracked(bool Tracked)
{
    tracked = Tracked;
}

// ============ utilities and others ============

DrawingPriority Animal::getDepth() const
{
    return DrawingPriority::ANIMAL_PRIORITY;
}

bool Animal::typeofent() const
{
    return true;
}

bool Animal::outsideCage(Vec2d position) const
{
    Cage* cagePtr = getCagePtr();

    double r = getRadius();
    double x = position.x();
    double y = position.y();

    double leftLimit = cagePtr->getLeftLimit(true);
    double rightLimit = cagePtr->getRightLimit(true);
    double topLimit = cagePtr->getTopLimit(true);
    double bottomLimit = cagePtr->getBottomLimit(true);

    return ((x - r <= leftLimit) || (x + r >= rightLimit) || (y - r <= topLimit) || (y + r >= bottomLimit));
}

bool Animal::isSatiated() const
{
    if (getAppConfig().animal_satiety_min>getEnergy())
    {
        return false;
    }
    else if ((getAppConfig().animal_satiety_max>getEnergy())&&(state == FEEDING))
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool Animal::getTracked() const
{
    return tracked;
}

void Animal::setCancer(const Vec2d& Pos){
    animalOrgan->setCancerAt(Pos);
}

