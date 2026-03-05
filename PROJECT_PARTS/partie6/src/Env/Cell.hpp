/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Substance.hpp>
#include <Config.hpp>
#include <Application.hpp>
#include <Interface/Updatable.hpp>

class CellsLayer;

class Cell: public Updatable
{
public:

    Cell(CellsLayer* layer) ;

    virtual ~Cell();

    /*!
     * @brief returns the quantity of the substance specified by id contained in cellSub_
     * @param SubstanceId id
     */
    double getSubIdQuant(SubstanceId id) const;

    /*!
     * @brief adds sub to cellSub_
     * @param Substance sub
     */
    void updateSub(const Substance& sub);

    /*!
     * @brief takes a fraction of the substance specified by id from cellSub_
     * @brief then adds it to the target cell
     * @param SubstanceId id, Cell* cell the target cell, double the fraction of substance taken
     */
    void takeFrom(SubstanceId id,Cell* cell,double fraction);

    void setSub();
    CellCoord getPos() const;
    Substance* getSubst() const;

    /*!
     * @brief substracts sub from cellSub_
     * @param Substance sub
     */
    void takefromCell(Substance& taken);

    double getDelta(SubstanceId id);


    //call the functions with the same name from cellsLayer_ (this is to avoid getOrgan)
    void updateCellsLayerAt(const CellCoord& pos, const Substance& diffusedSubst);
    bool isOut(const CellCoord& ) const;
    bool isWithinTheConfines(const CellCoord& coord) const;
    void setOrganAt(const CellCoord& Pos);
    void setCancerAtCoord(const CellCoord& Pos);
    //
private:
    Substance* cellSub_;
    CellsLayer* cellsLayer_;
};
