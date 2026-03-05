/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

//#include "Application.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <Env/Cage.hpp>
#include <memory>
#include <Env/Hamster.hpp>
#include <Env/Pellets.hpp>
#include <Types.hpp>
#include <Interface/Drawable.hpp>
#include <Interface/Updatable.hpp>

class Lab: public Updatable, public Drawable
{
public:

    /*!
    * @brief Divides the size of the lab by the min size of a cage or two times hamster size (whichever is bigger)
    * @returns The closest integer less than or equal to the result of the division which is the max number of cages allowed
    */
    unsigned int maxCageNumber() const;


    /*!allowed
    * @brief Creates the lab_ vector with nbCagesPerRow cages per row and nbCagesPerRow columns
    * @brief initializes each cage  to the correct coordinate and size
    * @param int nbCagesPerRow the number of cages we want in each row
    */
    void makeBoxes(unsigned int nbCagesPerRow);

    /*!
     * @brief Default constructor for Lab class
     * @details Creates a Lab with getAppConfig().simulation_lab_nb_boxes nb of boxes
     */
    Lab();

    /*!
     * @brief Finds the number of cages per row
     * @returns the size of lab_ which is the number of cages per row
     */
    unsigned int getNbCagesPerRow() const;

    /*!
     * @brief Increases the number of cages per row by one as long as the number of cages is smaller than maxCageNumber
     */
    void addCageToRow();

    /*!
     * @brief Reduces the number of cages per row by oneas long as the number of cages is greater than 0
     */
    void removeCageFromRow();

    /*!
     * @brief Updates the contents of the cage every after a time dt
     * @param Sf::Time dt
     */
    virtual void update(sf::Time dt) override;

    /*!
     * @brief Draws the cages in lab and the entities in entities (as long as they are alive)
     * @brief in the priority order specified in drawing priority
     * @param sf::RenderTarget& targetWindow
     */
    virtual void drawOn(sf::RenderTarget& targetWindow) const override;

    /*!
     * @brief Updates the contents of the cage every after a time dt
     * @param a period of time dt
     */
    void reset(bool intern = true);

    //! added
    Lab(const Lab&) = delete; // forbids copy

    /*!
     * @brief Adds a unique pointer entity to the vector of entities
     * @param a pointer to an Entity
     */
    bool addEntity(Entity*);

    /*!
     * @brief Adds a unique pointer entity in which a type Hamster has been allocated to the vector of entities
     * @brief uses addEntity
     * @param a pointer to a Hamster
     */
    bool addAnimal(Hamster* newHamsterPtr);

    /*!
     * @brief Adds a unique pointer entity in which a type Pellet has been allocated to the vector of entities
     * @brief uses addEntity
     * @param a pointer to a Pellet
     */
    bool addFood(Pellets* newPelletPtr);

    /*!
     * @brief Checks whether a position is within the confines of a Lab
     * @param a Vec2d (coordinates of the position)
     */
    bool inLab(const Vec2d& position) const;
    //!

    /*!
     * @brief finds the row in lab_ where the entity is located
     * @param a pointer to an Entity
     */
    int findrow(Entity*) const;

    /*!
     * @brief finds the column in lab_ where the entity is located
     * @param a pointer to an Entity
     */
    int findcolumn(Entity*) const;

    /*!
     * @brief finds the closest pellet to a hamster that is within the same cage and gives a pointer to that pellet to the hamster
     * @brief does that for every hamster in entities
     */
    void findclosestPellet() const;

    //Part 4.1

    /*!
     * @brief finds the hamster that is at the position specified
     * @brief pushes the pointer to that hamster in the argument tracked
     * @param a Vec2d (the coordinates of the location)
     */
    void trackAnimal(const Vec2d&);

    /*!
     * @brief calls the setTracked function of the animal with parameter true so that we know it is tracked
     * @param a pointer to an animal (the one we wish to track)
     */
    void trackAnimal(Animal*);

    /*!
     * @brief returns true if the pointer tracked is not the nullpointer false otherwise
     */
    bool isAnyTrackedAnimal() const;

    /*!
     * @brief if tracked is not nullptr switch views
     * @param a View (the one we wish to have)
     */
    void switchToView(View view);

    /*!
     * @brief calls the setTracked function of tracked with parameter false and sets tracked to nullptr
     */
    void stopTrackingAnyEntity();

    /*!
     * @brief updates the organ of the tracked animal
     */
    void updateTrackedAnimal();

    /*!
     * @brief draws the organ of the tracked animal on the target
     * @param sf::RenderTarget& targetWindow
     */
    void drawCurrentOrgan(sf::RenderTarget& target);

    // 6.1
    void nextSubstance();
    void increaseCurrentSubst();
    void decreaseCurrentSubst();
    double getDelta(SubstanceId id);
    SubstanceId getCurrentSubst();

    /*!
     * @brief sets a TumoralCell in the organ of the tracked animal at the position specified
     * @param a Vec2d (the coordinates of the location)
     */
    void setCancerAt(const Vec2d& pos);

    ~Lab();

private:
    std::vector<std::vector<Cage*>> lab_;
    std::vector<std::unique_ptr<Entity>>  entities_;
    //Part 4.1
    Animal* tracked = nullptr;

    // 6.1
    /*double deltaGlucose_;
    double deltaBromo_;
    double deltaVGEF_;*/
};


