#include <Env/Cell.hpp>
#include <Env/CellsLayer.hpp>

Cell::Cell(CellsLayer* layer) : cellsLayer_(layer)
{
    cellSub_ = new Substance();
}

Cell::~Cell()
{
    delete cellSub_;
}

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

CellCoord Cell::getPos() const
{
    return cellsLayer_->getPos();
}

void Cell::takefromCell(Substance& taken)
{
    (*cellSub_) -= taken;
}

void Cell::setSub()
{
    Substance sub(getDelta(VGEF), getAppConfig().base_glucose + getDelta(GLUCOSE), getAppConfig().base_bromo + getDelta(BROMOPYRUVATE));
    *cellSub_ = sub;
}

double Cell::getDelta(SubstanceId id)
{
    return cellsLayer_->getDelta(id);
}

Substance* Cell::getSubst() const
{
    return cellSub_;
}

//replacing get organ
void Cell::updateCellsLayerAt(const CellCoord& pos, const Substance& diffusedSubst){
    cellsLayer_->updateCellsLayerAt(pos,diffusedSubst);
}

bool Cell::isOut(const CellCoord& coord) const{
    return cellsLayer_->isOut(coord);
}

bool Cell::isWithinTheConfines(const CellCoord& coord) const{
    return cellsLayer_->isWithinTheConfines(coord);
}

void Cell::setOrganAt(const CellCoord& Pos){
    cellsLayer_->setOrganAt(Pos);
}
void Cell::setCancerAtCoord(const CellCoord& Pos){
    cellsLayer_->setCancerAtCoord(Pos);
}
