/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Substance.hpp>
#include <Config.hpp>
#include <Application.hpp>

class CellsLayer;

class Cell
{
public:
    Cell(CellsLayer* layer) : cellsLayer_(layer)
    {
        cellSub_ = new Substance();
    }

    virtual ~Cell()
    {
        delete cellSub_;
        //cellSub_ = nullptr;
        //! should absolutely not delete the cellsLayer_!
    }

    double getSubIdQuant(SubstanceId id) const;

    void updateSub(const Substance& sub);

    void takeFrom(SubstanceId id,Cell* cell,double fraction);

    //Part 5.1 abstract update

    virtual void update(sf::Time dt)=0;

    void setSub()
    {
        Substance a(0., getAppConfig().base_glucose, getAppConfig().base_bromo);
        // std::cerr << a << std::endl;
        *cellSub_ = a;
    }

    CellCoord getPos();

    Substance* getSubst()
    {
        return cellSub_;
    }

    void takefromCell(Substance& taken);

    Organ* getOrgan();

    CellsLayer* getCellsLayer()
    {
        return cellsLayer_;
    }

private:
    Substance* cellSub_;
    CellsLayer* cellsLayer_;
};
