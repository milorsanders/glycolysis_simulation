/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Utility/Utility.hpp>
#include <Env/BloodCell.hpp>
#include <Env/ECMCell.hpp>
#include <Env/OrganCell.hpp>
#include <Env/Organ.hpp>
#include <Types.hpp>


class CellsLayer
{
public:

    CellsLayer(CellCoord& pos,Organ* org) : logiPos_(pos),organ_(org)
    {
        ecmCell_ = new ECMCell(this);
        organCell_ = nullptr;
        bloodCell_ = nullptr;
    }

    ~CellsLayer()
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

    bool hasECMCell() const;
    bool hasOrganCell() const;
    bool hasBloodCell() const;

    void setECM();
    void setOrganCell();
    void setBlood(TypeBloodCell);

    void updateSubstance(const Substance& sus);

    double getECMQuantity(SubstanceId id);
    double getOrganCellQuantity(SubstanceId id);
    double getBloodQuantity(SubstanceId id);

    void organCellTakeFromECM(SubstanceId id, double fraction);
    bool isOut(const CellCoord& coord) const;
private:
    CellCoord logiPos_;
    ECMCell* ecmCell_;
    OrganCell* organCell_;
    BloodCell* bloodCell_;
    Organ* organ_;
};
