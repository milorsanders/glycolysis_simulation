#include <Env/CellsLayer.hpp>
#include <Env/BloodCell.hpp>
#include <Env/ECMCell.hpp>
#include <Env/OrganCell.hpp>
#include <Env/Organ.hpp>


CellsLayer::CellsLayer(CellCoord& pos,Organ* org) : logiPos_(pos),organ_(org)
{
    ecmCell_ = new ECMCell(this);
    organCell_ = nullptr;
    bloodCell_ = nullptr;
}

CellsLayer::~CellsLayer()
{
    if(ecmCell_)
    {
        delete ecmCell_;
    }
    if(organCell_)
    {
        delete organCell_;
    }
    if(bloodCell_)
    {
        delete bloodCell_;
    }
    //! doesn't delete organ
    //! the organ still lives if a cell is destroyed
}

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

void CellsLayer::updateSubstance(const Substance& sus)
{
    ecmCell_->updateSub(sus);
}

double CellsLayer::getECMQuantity(SubstanceId id)
{
    return ecmCell_->getSubIdQuant(id);
}
double CellsLayer::getOrganCellQuantity(SubstanceId id)
{
    return organCell_->getSubIdQuant(id);
}
double CellsLayer::getBloodQuantity(SubstanceId id)
{
    return bloodCell_->getSubIdQuant(id);
}

void CellsLayer::organCellTakeFromECM(SubstanceId id, double fraction)
{
    ecmCell_->takeFrom(id,organCell_,fraction);
}

void CellsLayer::takeFromBloodCellToECMCell(Substance diffusedSubst)
{
    ecmCell_->updateSub(diffusedSubst);
}

bool CellsLayer::isOut(const CellCoord& coord) const
{
    return organ_->isOut(coord);
}

void CellsLayer::update(sf::Time dt)
{
    if (ecmCell_)
    {
        ecmCell_->update(dt);
    }
    if (bloodCell_)
    {
        bloodCell_->update(dt);
    }
    if (organCell_)
    {
        organCell_->update(dt);
        if (organCell_->isOutOfLuck())
        {
            delete organCell_;
            organCell_ = nullptr;
        }
    }
}

Organ* CellsLayer::getOrgan()
{
    return organ_;
}

double CellsLayer::gettotalECMConcentration(SubstanceId id)
{
    return ecmCell_->getSubIdQuant(id);
    //return 0;
}
