/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Env/Cell.hpp>
#include <cmath>
#include <Random/Random.hpp>


class OrganCell: public Cell
{
public:
    OrganCell(CellsLayer* layer):Cell(layer){}

    ~OrganCell(){};

    /*!
     * \brief is responsible for the cellular division
     * \brief is polymorphic and uses polymorphic methods therefore adapts to TumoralCell to avoid code duplication
     * \param dt a time step
     */
    virtual void update(sf::Time dt) ;

    /*!
     * \brief true if energy is smaller than zero, false otherwise
     */
    bool isOutOfLuck() const;

    //getters for the values needed for krebs cycle and glycolisis polymorphic methods therefore adapts to TumoralCell to avoid code duplication
    virtual double getFractUptake() const ;
    double getKrebsKm() const ;
    double getKrebsVmax() const ;
    virtual double getGlycolysisKm() const ;
    virtual double getGlycolysisVmax() const ;
    virtual double getFractGlu() const ;

    /*!
     * \brief returns the result of the formula given to us to calculate the rate of energy production in the Krebs cycle
     * \brief uses polymorphic methods to adpt to TumorCell
     * \brief reduces the concentration of glucose
     */
    double KrebsRate() ;

    /*!
     * \brief returns the result of the formula given to us to calculate the rate of energy production in the glycolysis cycle
     * \brief uses polymorphic methods to adpt to TumorCell
     * \brief reduces the concentration of glucose
     */
    double GlycolysisRate() ;

    /*!
     * \brief returns the sum of the GlycolysisRate+KrebsRate
     */
    virtual double ATPSynthesis() ;

    /*!
     * \brief returns true if energy is above division energy and the counter is over the number of cycles
     */
    virtual bool canDivide() const;

    /*!
     * \brief reduces the energy by the energy price of cellular division
     */
    virtual void everythingHasAPrice() ;

    /*!
     * \brief sets the number of cycles before cellular division
     */
    virtual double setNumberofCycles() ;

    /*!
     * \brief determines the coordinates of the neighbouring cell in which the cell will divide (randomn direct neighbor)
     * \brief happens if within the confines of the organ
     * \brief returns CellCoord the position of the cell in which the division will happen
     */
    virtual CellCoord target();

    /*!
     * \brief returns true if not out and within the limits of the organ, else false
     * \param CellCoord the position pos of the cell we want to check
     */
    virtual bool positionCondition(const CellCoord& pos) const;

    /*!
     * \brief sets the targeted cell (target()) to an organCell
     */
    virtual void multiply();

    /*!
     * \brief creates a vector of the coordinates of all the neighboring CellsLayers in which an organcell could expand
     */
    virtual std::vector<CellCoord> listofNeighbors() const;

    void Expand();
protected:
    double atp_= 100;
    double N = setNumberofCycles();
    double counter = 0;
};

