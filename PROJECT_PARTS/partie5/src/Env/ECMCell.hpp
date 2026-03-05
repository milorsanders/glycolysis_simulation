/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Cell.hpp>
#include <Types.hpp>


class ECMCell: public Cell
{
public:
    ECMCell(CellsLayer* layer):Cell(layer)
    {
        // std::cerr<<*getSubst()<<std::endl;
    }

    virtual void update(sf::Time dt) override {}

    ~ECMCell(){};
private:
};
