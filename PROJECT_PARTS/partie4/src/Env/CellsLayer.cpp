#include <Env/CellsLayer.hpp>


bool CellsLayer::hasECMCell() const{
    if (ecmCell_){
        return true;
    }
    else{
        return false;
    }
}

bool CellsLayer::hasOrganCell() const{
    if (organCell_){
        return true;
    }
    else{
        return false;
    }
}
bool CellsLayer::hasBloodCell() const
{
    if(bloodCell_)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void CellsLayer::setECM()
{
    if (!ecmCell_)
    {
        ecmCell_ = new ECMCell(this);
    }
}
void CellsLayer::setOrganCell()
{
    if (!organCell_)
    {
        organCell_ = new OrganCell(this);
    }
}
void CellsLayer::setBlood(TypeBloodCell typ)
{
    if (!bloodCell_)
    {
        bloodCell_ = new BloodCell(this, typ);
    }
}

void CellsLayer::updateSubstance(const Substance& sus){
    ecmCell_->updateSub(sus);
}

double CellsLayer::getECMQuantity(SubstanceId id){
    return ecmCell_->getSubIdQuant(id);
}
double CellsLayer::getOrganCellQuantity(SubstanceId id){
    return organCell_->getSubIdQuant(id);
}
double CellsLayer::getBloodQuantity(SubstanceId id){
    return bloodCell_->getSubIdQuant(id);
}

void CellsLayer::organCellTakeFromECM(SubstanceId id, double fraction){
    ecmCell_->takeFrom(id,organCell_,fraction);
}

bool CellsLayer::isOut(const CellCoord& coord) const{
    return organ_->isOut(coord);
}

