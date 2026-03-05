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
    BloodCell(CellsLayer* layer,TypeBloodCell tp);

    /*!
     *@brief Diffuses cellSub within a radius(a square in reality) according to the given formula if capillary
     */
   virtual void update(sf::Time dt) override;

    ~BloodCell(){};

private:
    TypeBloodCell type;
};

