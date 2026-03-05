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
    /*!
     * @brief constructs hamster using position and AppConfig parameters for energy and speed
     */
    Hamster(Vec2d position);


    // =============== appConfig getters specific to hamsters ===============

    /*!
     * @brief gets specific hamster texture
     */
    virtual sf::Texture& getTexture() const override;

    /*!
     * @brief gets specific hamster size
     */
    virtual double getSpriteSize() const override;

    /*!
     * @brief gets specific hamster longevity
     */
    virtual sf::Time getLongevity() const override;

    /*!
     * @brief gets specific energy consumption for hamsters
     */
    virtual double getBaseEnergyConsumption() const override;

    /*!
     * @brief gets specific amount of energy consumed during timestep
     */
    virtual double mouthfulenergy() const override;
    /*!
     * @brief gets speed for normal conditions
     */
    virtual double getBaseSpeed() const override;
    /*!
     * @brief gets speed when lower energy
     */
    virtual double getMinSpeed() const override;


    // =============== update and management ===============
    /*!
     * @brief sets states based on current hamster parameters
     */
    virtual void updateState() override;

    /*!
     * @brief determines if hamster can be added to cage
     */
    virtual bool canBeConfinedIn(Cage*) const override;

    /*!
     * @brief determines if hamsters can be consumed by entity
     */
    virtual bool canConsume(Entity const*) const override;

    /*!
     * @brief determines if hamsters can be consumed by hamsters
     * @returns false
     */
    virtual bool consumableBy(Hamster const*) const override;

    /*!
     * @brief determines if hamsters can be consumed by pellets
     * @returns false
     */
    virtual bool consumableBy(Pellets const*) const override;

private:
};
