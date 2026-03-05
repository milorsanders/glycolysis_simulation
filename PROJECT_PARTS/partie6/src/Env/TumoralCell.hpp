/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/OrganCell.hpp>
#include <Random/Random.hpp>


class TumoralCell: public OrganCell
{
public:
    TumoralCell(CellsLayer* layer):OrganCell(layer){
        N=TumoralCell::setNumberofCycles();
    }

    ~TumoralCell(){};

    //getters for the values needed for krebs cycle and glycolisis
    virtual double getFractUptake() const override ;
    virtual double getGlycolysisKm() const override;
    virtual double getGlycolysisVmax() const override;
    virtual double getFractGlu() const override ;

    /*!
     * \brief returns the sum of the GlycolysisRate
     */
    virtual double ATPSynthesis() override ;

    /*!
     * \brief returns true if energy is above division energy and the counter is over the number of cycles
     */
    virtual bool canDivide() const override ;

    /*!
     * \brief reduces the energy by the energy price of cellular division
     */
    void everythingHasAPrice() override;

    /*!
     * \brief sets the number of cycles before cellular division
     */
    virtual double setNumberofCycles() override ;

    /*!
     * \brief returns true if not out and within the limits of organview, else false
     * \param CellCoord the position pos of the cell we want to check
     */
    virtual bool positionCondition(const CellCoord& pos) const override;

    /*!
     * \brief sets the targeted cell (target()) to an organCell
     */
    virtual void multiply() override;

    /*!
     * \brief creates a vector of the coordinates of all the neighboring CellsLayers in which an organcell could expand
     */
    virtual std::vector<CellCoord> listofNeighbors() const override;
private:
};
