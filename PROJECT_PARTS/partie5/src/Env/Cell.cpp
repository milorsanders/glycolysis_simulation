#include <Env/Cell.hpp>
#include <Env/CellsLayer.hpp>

class CellsLayer;

double Cell::getSubIdQuant(SubstanceId id) const
{
    return (*cellSub_)[id];
}

void Cell::updateSub(const Substance& sub)
{
    *cellSub_ += sub;
}

void Cell::takeFrom(SubstanceId id,Cell* cell,double fraction)
{
    Substance receiver;
    (*cellSub_).uptakeOnGradient(fraction,receiver,id);
    (*cell).updateSub(receiver);
}

CellCoord Cell::getPos()
{
    return cellsLayer_->getPos();
}

void Cell::takefromCell(Substance& taken)
{
    (*cellSub_) -= taken;
}

Organ* Cell::getOrgan()
{
    return cellsLayer_->getOrgan();
}
