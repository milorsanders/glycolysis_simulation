/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <Types.hpp>
#include <Env/Entity.hpp>

class Organ;

class Animal : public Entity
{
public:
    // =============== constructors and destructors ===============
    /*!
     * @brief constructs Animal using postion, energy, and speed
     */
    Animal(Vec2d position, double energy, double speed);
    /*!
     * @brief virtual destructor specified in subclasses
     */
    virtual ~Animal();


    // =============== update and state functions ===============
    /*!
     * @brief updates animal based on its state
     */
    virtual void update(sf::Time dt) override;
    /*!
     * @brief sets the hamster angle towards the center
     * @brief gives energy to the animal
     * @brief takess energy from the pellet
     */
    void Feeding();
    /*!
     * @brief updates energy levels when feeding
     */
    void absorbing();

    /*!
     * @brief draws organ by calling drawOn of animalOrgan
     */
    void drawOrgan(sf::RenderTarget& target);
    /*!
     * @brief draws organ by calling update of animalOrgan
     */
    void updateOrgan();
    /*!
     * @brief virtual destructor specified in subclasses
     */
    virtual void updateState() = 0;


    // =============== move functions ===============
    /*!
     * @brief movements of animal using speed
     */
    virtual void move(sf::Time dt);
    /*!
     * @brief movements of animal using force
     */
    virtual void move(const Vec2d& force, sf::Time dt);
    /*!
     * @brief calculates force vector
     */
    Vec2d force();


    // =============== getters ===============
    /*!
     * @brief calculates speed vector using current speed and heading
     */
    Vec2d getSpeedVector() const;
    /*!
     * @brief returns varying angle values with different probabilities
     */
    Angle getNewRotation() const;
    /*!
     * @brief returns the maximum speed in current state
     * @brief different speeds are returned based on energy levels and animal type
     */
    double getMaxSpeed() const;
    /*!
     * @brief returns current state
     */
    AnimalState getState() const;
    /*!
     * @brief returns tracked attribute
     */
    virtual bool getTracked() const override;

    /*!
     * @brief gets base energy consumption (specific to subclasses)
     */
    virtual double getBaseEnergyConsumption() const = 0;
    /*!
     * @brief gets amount of energy consumed during timestep (specific to subclasses)
     */
    virtual double mouthfulenergy() const = 0;
    /*!
     * @brief gets speed of animals under normal energy levels (specific to subclasses)
     */
    virtual double getMinSpeed() const = 0;
    /*!
     * @brief gets speed of animals when normal energy levels (specific to subclasses)
     */
    virtual double getBaseSpeed() const = 0;


    // =============== setters ===============
    /*!
     * @brief state setter
     */
    void setState(enum AnimalState st8);
    /*!
     * @brief speed setter
     */
    void setSpeed(double);
    /*!
     * @brief tracked attribute setter
     */
    void setTracked(bool Tracked);


    // =============== substance diffusion ===============
    /*!
     * @brief switches current substance of animalOrgan
     */
    void nextSubstance();
    /*!
     * @brief increases or decreases substance in animalOrgan based based on subtract bool
     */
    void updateCurrentSubst(bool subtract);
    /*!
     * @brief gets current substance of animalOrgan
     */
    SubstanceId getCurrentSubst();
    /*!
     * @brief gets delta of animalOrgan
     */
    double getDelta(SubstanceId id);

    // =============== utilities and others ===============
    /*!
     * @brief determines if animal is outside cage
     */
    bool outsideCage(Vec2d position) const;
    /*!
     * @brief determines if animal is satiated (over certain energy levels or feeding)
     */
    bool isSatiated() const;
    /*!
     * @brief returns drawing depth priority for animals
     */
    virtual DrawingPriority getDepth() const override;
    /*!
     * @brief returns true (for animals)
     */
    virtual bool typeofent() const override;
    /*!
     * @brief calls setCancerAt of animalOrgan
     */
    void setCancer(const Vec2d& Pos);

protected:
    /*!
     * @brief deletes old organ and assigns a new organ to an animal
     */
    void transplant(Organ*);

private:
    AnimalState state;
    double speed;
    sf::Time counter;
    Organ* animalOrgan;
    bool tracked = false;
};
