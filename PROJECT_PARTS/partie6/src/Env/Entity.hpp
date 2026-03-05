/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Types.hpp>
#include <SFML/Graphics.hpp>
#include <Utility/Vec2d.hpp>
#include <Utility/Utility.hpp>
#include <Env/Cage.hpp>
#include <Env/CircularBody.hpp>
#include <Interface/Drawable.hpp>
#include <Interface/Updatable.hpp>


class Hamster;
class Pellets;

class Entity: public CircularBody, public Drawable, public Updatable
{
public:
    // =============== constructors and destructors ===============
    /*!
     * @brief constructs entity with position and energy
     */
    Entity(Vec2d position, double energy);
    /*!
     * @brief virtual destructor
     */
    virtual ~Entity() = default;


    // =============== getters ===============
    /*!
     * @brief gets position attribute
     */
    Vec2d getPosition() const;
    /*!
     * @brief gets angle attribute
     */
    Angle getAngle() const;
    /*!
     * @brief gets age attribute
     */
    sf::Time getAge() const;
    /*!
     * @brief gets energy
     */
    double getEnergy() const;
    /*!
     * @brief gets cage pointer
     */
    Cage* getCagePtr() const;
    /*!
     * @brief gets closestpellet
     */
    Entity* getClosestPellet() const;
    /*!
     * @brief gets longevity
     */
    virtual sf::Time getLongevity() const;
    /*!
     * @brief override of pure virtual from circular body
     */
    virtual Vec2d getCenter() const override;
    /*!
     * @brief override of pure virtual from circular body
     */
    virtual double getRadius() const override;
    /*!
     * @brief gets sprite size (defined in subclasses)
     */
    virtual double getSpriteSize() const = 0;  // pure virtual
    /*!
     * @brief gets texture for sprite (defined in subclasses)
     */
    virtual sf::Texture& getTexture() const = 0;  // pure virtual

    // =============== setters ===============
    /*!
     * @brief sets position
     */
    void setPosition(Vec2d newPosition);
    /*!
     * @brief sets angle
     */
    void setAngle(Angle angle);
    /*!
     * @brief sets age
     */
    void setAge(sf::Time newAge);
    /*!
     * @brief sets energy
     */
    void setEnergy(double energy);
    /*!
     * @brief sets angle
     */
    void setCagePtr(Cage* newCagePtr);
    /*!
     * @brief sets closestPellet to pointer of closest pellet and nullptr if there isn't any
     */
    void setClosestPellet(Entity*);

    // =============== update and display functions ===============
    /*!
     * @brief draws entity on window
     */
    void drawOn(sf::RenderTarget& targetWindow) const override;
    /*!
     * @brief checks if entity is dead
     */
    bool hasDied() const;


    // =============== utilities and others ===============
    /*!
     * @brief adjusts position if too close to the wall
     */
    void adjustposition(Cage*);
    /*!
     * @brief returns normalised vector from angle
     */
    virtual Vec2d getHeading() const;
    /*!
     * @brief allows to distinguish between hamster and pellets (specific to subclasses)
     * @return true if animal and false otherwise
     */
    virtual bool typeofent() const = 0;
    /*!
     * @brief returns if entity can be confined by cage (specific to subclasses)
     */
    virtual bool canBeConfinedIn(Cage*) const = 0;
    /*!
     * @brief returns if entity is being tracked (specific to subclasses)
     */
    virtual bool getTracked() const = 0;
    /*!
     * @brief returns if an entity is consumable (specific to subclasses)
     */
    virtual bool canConsume(Entity const*) const = 0;
    /*!
     * @brief returns if entity is consumable by hamsters (specific to subclasses)
     */
    virtual bool consumableBy(Hamster const*) const = 0;
    /*!
     * @brief returns if entity is consumable by pellets (specific to subclasses)
     */
    virtual bool consumableBy(Pellets const*) const = 0;

private:
    Vec2d position;
    Angle angle;
    sf::Time age;
    double energy;
    Cage* cagePtr; //Neither of these two objects are to be deleted by the animal when it dies so not in destructor
    Entity* closestpellet; // This is a ptr to the closest pellet, it is by default a nullptr because we assume the cage is initially empty and for a pellet it is nullptr
};





