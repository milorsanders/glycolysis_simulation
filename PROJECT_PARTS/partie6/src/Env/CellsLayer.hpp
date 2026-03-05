/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Utility/Utility.hpp>
#include <Env/Substance.hpp>
#include <Types.hpp>
#include <Interface/Updatable.hpp>

class Organ;
class Cell;
class ECMCell;
class OrganCell;
class TumoralCell;
class BloodCell;

class CellsLayer: public Updatable
{
public:

    // =============== constructor and destructor ===============
    /*!
     * @brief creates cellsLayer with ECM cell and no blood cells and organ cells
     */
    CellsLayer(CellCoord& pos,Organ* org);

    /*!
     * @brief
     */
    ~CellsLayer();


    // =============== cell type functions ===============
    /*!
     * @brief updates each of the layers of CellsLayers
     * @param sf::Time dt a time increment
     */
    void update(sf::Time dt);

    /*!
     * @brief returns false if the pointer to ECMCell is the nullptr, true otherwise
     */
    bool hasECMCell() const;

    /*!
     * @brief returns false if the pointer to OrganCell is the nullptr, true otherwise
     */
    bool hasOrganCell() const;

    /*!
     * @brief returns false if the pointer to bloodCell is the nullptr, true otherwise
     */
    bool hasBloodCell() const;

    /*!
     * @brief hastumoral_ getter
     */
    bool hasCancer() const;

    /*!
     * @brief dynamically allocates a new ECMCell to the ecmCell_ argument
     */
    void setECM();

    /*!
     * @brief dynamically allocates a new OrganCell to the organCell_ argument
     */
    void setOrganCell();

    /*!
     * @brief sets Organ cell at specific postion through setOrganAt
     * @brief used when not able to directly operate on a cellsLayer
     */
    void setOrganAt(const CellCoord& Pos);

    /*!
     * @brief dynamically allocates a new BloodCell to the passing the argument TypeBloodCell in the Constructor
     * @param TypeBloodCell
     */
    void setBlood(TypeBloodCell);

    /*!
     * @brief sets the organ cell to a new TumoralCell and sets hastumoral to true
     */
    void setCancer();

    /*!
     * @brief
     */
    void setCancerAtCoord(const CellCoord& Pos);


    // =============== position functions ===============
    /*!
     * @brief logiPos_ getter
     */
    CellCoord getPos() const;

    /*!
     * @brief returns true if coord is within the limits of organview false otherwise
     * @param CellCoord coord
     */
    bool isOut(const CellCoord& coord) const;

    /*!
     * @brief
     */
    bool isWithinTheConfines(const CellCoord& coord) const;


    // =============== substance update functions ===============
    /*!
     * @brief calls the updateSub method of ecmcCell_ with sus as parameter
     * @param TypeBloodCell
     */
    // does the same as takeFromBloodCellToECMCell
    // void updateSubstance(const Substance& sus);

    /*!
     * @brief returns the quantity of the substance specified by id present in ecmCell_
     * @param SubstanceId
     */
    double getECMQuantity(SubstanceId id);

    /*!
     * @brief returns the quantity of the substance specified by id present in organCell_
     * @param SubstanceId
     */
    double getOrganCellQuantity(SubstanceId id);

    /*!
     * @brief returns the quantity of the substance specified by id present in bloodCell_
     * @param SubstanceId
     */
    double getBloodQuantity(SubstanceId id);

    /*!
     * @brief takes a fraction of the quantity of the substance specified by id from ecmCell_ and adds it to the organCell_
     * @param SubstanceId
     */
    void organCellTakeFromECM(SubstanceId id, double fraction);

    /*!
     * @brief adds diffusedSubst to ecmCell
     */
    void takeFromBloodCellToECMCell(const Substance& diffusedSubst);

    /*!
     * @brief updates cellsLayer at specific position
     * @brief will add diffused substance to ecmCell
     * @brief used when not able to directly operate on a cellsLayer
     */
    void updateCellsLayerAt(const CellCoord& pos, const Substance& diffusedSubst);

    /*!
     * @brief gets delta of specified substance through getDelta of organ
     */
    double getDelta(SubstanceId id);

private:
    CellCoord logiPos_;
    ECMCell* ecmCell_;
    OrganCell* organCell_;
    BloodCell* bloodCell_;
    Organ* organ_;
    bool hastumoral_;
};
