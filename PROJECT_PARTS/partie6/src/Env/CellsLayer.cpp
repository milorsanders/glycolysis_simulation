#include <Env/CellsLayer.hpp>
#include <Env/BloodCell.hpp>
#include <Env/ECMCell.hpp>
#include <Env/OrganCell.hpp>
#include <Env/Organ.hpp>
#include <Env/TumoralCell.hpp>


CellsLayer::CellsLayer(CellCoord& pos,Organ* org) : logiPos_(pos),organ_(org),hastumoral_(false)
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


// =============== cell type functions ===============

void CellsLayer::update(sf::Time dt)
{
    if(ecmCell_)
    {
        ecmCell_->update(dt);
    }
    if(bloodCell_)
    {
        bloodCell_->update(dt);
    }
    if(organCell_)
    {
        organCellTakeFromECM(GLUCOSE,organCell_->getFractUptake());
        organCellTakeFromECM(BROMOPYRUVATE,organCell_->getFractUptake());
        organCell_->update(dt);
        if(organCell_->isOutOfLuck())
        {
            delete organCell_;
            if (hasCancer())
            {
                hastumoral_=false;
            }
            organCell_ = nullptr;
        }
    }
}

bool CellsLayer::hasECMCell() const
{
    if (ecmCell_)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool CellsLayer::hasOrganCell() const
{
    if (organCell_)
    {
        return true;
    }
    else
    {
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

bool CellsLayer::hasCancer() const
{
    return hastumoral_;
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

void CellsLayer::setOrganAt(const CellCoord& Pos)
{
    organ_->setOrganAt(Pos);
}

void CellsLayer::setBlood(TypeBloodCell typ)
{
    if (!bloodCell_)
    {
        bloodCell_ = new BloodCell(this, typ);
    }
}

void CellsLayer::setCancer()
{
    if (!hasCancer())
    {
        if (organCell_)
        {
            delete organCell_;
        }
        organCell_ = new TumoralCell(this);
        hastumoral_= true;
    }
}

void CellsLayer::setCancerAtCoord(const CellCoord& Pos)
{
    organ_->setCancerAtCoord(Pos);
}


// =============== position functions ===============

CellCoord CellsLayer::getPos() const
{
    return logiPos_;
}

bool CellsLayer::isOut(const CellCoord& coord) const
{
    return organ_->isOut(coord);
}

bool CellsLayer::isWithinTheConfines(const CellCoord& coord) const
{
    return organ_->isWithinTheConfines(coord);
}


// =============== substance update functions ===============

/* does the same as takeFromBloodCellToECMCell
void CellsLayer::updateSubstance(const Substance& sus)
{
    ecmCell_->updateSub(sus);
}*/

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
    ecmCell_->takeFrom(id, organCell_, fraction);
}

void CellsLayer::takeFromBloodCellToECMCell(const Substance& diffusedSubst)
{
    ecmCell_->updateSub(diffusedSubst);
}

void CellsLayer::updateCellsLayerAt(const CellCoord& pos, const Substance& diffusedSubst)
{
    organ_->updateCellsLayerAt(pos,diffusedSubst);
}

double CellsLayer::getDelta(SubstanceId id)
{
    return organ_->getDelta(id);
}
