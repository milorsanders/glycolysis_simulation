/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Substance.hpp>


class CellsLayer;

class Cell
{
public:
    Cell(CellsLayer* layer) : cellsLayer_(layer)
    {
        cellSub_ = new Substance;
    }

    ~Cell()
    {
        delete cellSub_;
        cellSub_ = nullptr;
        //! should absolutely not delete the cellsLayer_!
    }

    double getSubIdQuant(SubstanceId id) const;

    void updateSub(const Substance& sub);

    void takeFrom(SubstanceId id,Cell* cell,double fraction);

private:
    Substance* cellSub_;
    CellsLayer* cellsLayer_;
};
