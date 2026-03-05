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


class Lab{
public:
    unsigned int maxCageNumber() const;
    void makeBoxes(unsigned int nbCagesPerRow);

    Lab();

    unsigned int getNbCagesPerRow() const;

    void addCageToRow();
    void removeCageFromRow();

    void update(sf::Time dt);
    void drawOn(sf::RenderTarget& targetWindow);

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


