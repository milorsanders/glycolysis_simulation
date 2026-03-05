/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <Env/Cage.hpp>
#include <memory>
#include <Env/Hamster.hpp>
#include <Env/Pellets.hpp>
#include <Types.hpp>


class Lab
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
     * @param a period of time dt
     */
    void update(sf::Time dt);

    /*!
     * @brief Draws the cages in lab and the entities in entities (as long as they are alive)
     * @brief in the priority order specified in drawing priority
     * @param sf::RenderTarget& targetWindow
     */
    void drawOn(sf::RenderTarget& targetWindow);

    /*!
     * @brief Updates the contents of the cage every after a time dt
     * @param a period of time dt
     */
    void reset(bool intern = true);

    //! added
    Lab(const Lab&) = delete; // forbids copy
    bool addEntity(Entity*);

    bool addAnimal(Hamster* newHamsterPtr);
    bool addFood(Pellets* newPelletPtr);
    bool inLab(const Vec2d& position) const;
    //!

    //finds the row in lab_ where the entity is located
    int findrow(Entity*) const;
    //finds the column in lab_ where the entity is located
    int findcolumn(Entity*) const;

    //finds the closest pellet to a hamster and gives a pointer to that pellet to the hamster
    void findclosestPellet() const;

    //Part 4.1
    void trackAnimal(const Vec2d&);
    void trackAnimal(Animal*);
    bool isAnyTrackedAnimal() const;
    void switchToView(View view);
    void stopTrackingAnyEntity();

    void updateTrackedAnimal();
    void drawCurrentOrgan(sf::RenderTarget& target);

private:
    std::vector<std::vector<Cage*>> lab_;
    std::vector<std::unique_ptr<Entity>>  entities_;

    //Part 4.1
    Animal* tracked = nullptr;
};


