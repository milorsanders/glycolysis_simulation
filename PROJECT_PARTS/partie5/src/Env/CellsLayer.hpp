/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Utility/Utility.hpp>
#include <Env/Substance.hpp>
//#include <Env/Organ.hpp>
#include <Types.hpp>

class Organ;
class Cell;
class ECMCell;
class OrganCell;
class BloodCell;

class CellsLayer
{
public:

    CellsLayer(CellCoord& pos,Organ* org);

    ~CellsLayer();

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

    void update(sf::Time dt);

    CellCoord getPos()
    {
        return logiPos_;
    }

    void takeFromBloodCellToECMCell(Substance diffusedSubst);

    Organ* getOrgan();

    double gettotalECMConcentration(SubstanceId id);

private:
    CellCoord logiPos_;
    ECMCell* ecmCell_;
    OrganCell* organCell_;
    BloodCell* bloodCell_;
    Organ* organ_;
};
