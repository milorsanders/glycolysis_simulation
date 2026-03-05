/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Cell.hpp>
#include <Types.hpp>


class BloodCell: public Cell
{
public:
    BloodCell(CellsLayer* layer,TypeBloodCell tp):Cell(layer),type(tp){}

    virtual void update(sf::Time dt) override;

    ~BloodCell(){};

private:
    TypeBloodCell type;
};

