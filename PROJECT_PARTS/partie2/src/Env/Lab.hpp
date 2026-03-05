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

//! added
#include <Env/Hamster.hpp>
#include <Env/Pellets.hpp>
//!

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

    void reset(bool intern);

    //! added
    Lab(const Lab&) = delete; // forbids copy
    bool addEntity(Entity*);

    bool addAnimal(Hamster* newHamsterPtr);
    bool addFood(Pellets* newPelletPtr);
    bool inLab(const Vec2d& position) const;
    //!

private:
    std::vector<std::vector<Cage*>> lab_;
    //! added
    //Hamster* hamsterPtr;
    //Pellets* pelletPtr;
    //!
    std::vector<std::unique_ptr<Entity>>  entities_;
};

