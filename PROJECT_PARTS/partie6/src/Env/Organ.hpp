/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Application.hpp>
#include <Env/Animal.hpp>
#include <SFML/Graphics.hpp>
#include <Utility/Utility.hpp>
#include <Env/Substance.hpp>
#include <cmath>
#include<Interface/Drawable.hpp>
#include<Interface/Updatable.hpp>

class CellsLayer;

class Organ: public Updatable, public Drawable
{
public:

    // =============== constructors and destructors ===============
    /*!
     * @brief constructor for organ which generates ECM cells by default
     */
    Organ(bool generation=true);

    /*!
     * @brief destroys organ
     * @brief destroys cellsLayers
     */
    virtual ~Organ();

    // =============== generation ================
    /*!
     * @brief gets appConfig organ width
     */
    double getWidth() const;

    /*!
     * @brief gets appConfig organ height
     */
    double getHeight() const;


    // ========== blood system functions ===========

    void generateArtery(int leftCoord, int rightCoord);

    void generateCapillariesOnSide(sf::Vector2i dir, int startCoord);

    bool evaluateBloodPosition(sf::Vector2i pos) const;


    // ========== update and draw functions ===========

    /*!
     * @brief Updates the contents of the organ (Every CellsLayer and the representation of the organ)
     */
    virtual void update(sf::Time dt) override;

    /*!
     * @brief updates graphical representation if update is needed (which is the cas by default)
     */
    void updateRepresentation(bool updateNeeded = true);

    /*!
     * @brief draws vertexes on organ texture
     */
    void drawRepresentation();

    /*!
     * @brief sets transparency of vertexes with specified values for blood cells, organ cells, and cancer cells
     */
    void setTransparency(const std::vector<std::size_t>& indexes, int bloodNum, int orgNum, int canNum);

    /*!
     * @brief decides the transparency of cellslayers and substances based on types of cell present and amount of substances
     */
    virtual void updateRepresentationAt(const CellCoord& cll) ;

    /*!
     * @brief Updates the CellsLayer at position pos by taking diffusedSubst from the BloodCell and diffusing it to ECMCell
     * @param CellCoord pos, Substance diffusedSubst
     */
    void updateCellsLayerAt(const CellCoord& pos, const Substance& diffusedSubst);

    /*!
     * @brief gets concentration of specified substance at specified position
     */
    double getConcentrationAt(const CellCoord& pos, SubstanceId id);

    /*!
     * @brief converts organ texture to image and draws it on window
     */
    virtual void drawOn(sf::RenderTarget& target) const override;


    // ========== cell type management and position ===========

    /*!
     * @brief Returns true if the CellCoordinate is outside the organ, false otherwise
     * @param CellCoord the position
     */
    bool isOut(const CellCoord& ) const;

    /*!
     * @brief indicates whether coordinate is inside organ fragment
     */
    bool isWithinTheConfines(const CellCoord& coord) const;

    /*!
     * @brief Transforms a Vec2d position into a CellCoord
     * @param Vec2d position
     */
    virtual CellCoord toCellCoord(const Vec2d& pos) const;

    /*!
     * @brief sets organ cell at specified position
     */
    void setOrganAt(const CellCoord& Pos);

    enum class Kind : short {ECM, Organ, Artery, Capillary}; // to access : Organ::Kind::ECM

    /*!
     * @brief sets Tumoral cell at position Pos a cellCoord
     */
    void setCancerAtCoord(const CellCoord& Pos);

    /*!
     * @brief sets Tumoral cell at position Pos a Vec2d
     */
    void setCancerAt(const Vec2d& Pos);


    // ========== substance diffusion ===========
    /*!
     * @brief switches to next substance
     */
    void nextSubstance()
    {
        // current subst is cast to int, incremented, uses modulus to be cyclical, then is cast back to substance id
        currentSubst_ = static_cast<SubstanceId>((static_cast<int>(currentSubst_) + 1) % NB_SUBST);
    }

    /*!
     * @brief getter for current substance observed
     */
    SubstanceId getCurrentSubst()
    {
        return currentSubst_;
    }

    /*!
     * @brief adds or subtracts toAdd to/from old_delta
     */
    double addWithinBounds(double old_delta, bool subtract, double toAdd)
    {
        int factor(1);
        if(subtract)
        {
            factor = -1;
        }

        double delta = old_delta + factor * toAdd;

        if(not withinBounds(delta))
        {
            delta = old_delta;
        }

        return delta;
    }

    /*!
     * @brief evaluates if delta isn't above max value specified in appConfig
     */
    bool withinBounds(double delta)
    {
        return (fabs(delta) <= getAppConfig().substance_max_value);
    }

    /*!
     * @brief adds or subtracts to delta of current substance
     */
    void updateCurrentSubst(bool subtract)
    {
        switch(currentSubst_)
        {
        case GLUCOSE:
            deltaGlucose_ = addWithinBounds(deltaGlucose_, subtract, getAppConfig().delta_glucose);
            break;
        case BROMOPYRUVATE:
            deltaBromo_ = addWithinBounds(deltaBromo_, subtract, getAppConfig().delta_bromo);
            break;
        case VGEF:
            deltaVGEF_ = addWithinBounds(deltaVGEF_, subtract, getAppConfig().delta_vgef);
            break;
        case NB_SUBST:
            break;
        }
    }

    /*!
     * @brief gets delta of specified substance
     */
    double getDelta(SubstanceId id)
    {
        switch(id)
        {
        case GLUCOSE:
            return deltaGlucose_;
            break;
        case BROMOPYRUVATE:
            return deltaBromo_;
            break;
        case VGEF:
            return deltaVGEF_;
            break;
        case NB_SUBST:
            return 0.0;
            break;
        }
    }

    // no definition in cpp
    // void setConcentrationTransparency(std::vector<std::size_t> indexes, int x, int y);
    // getter for cells layers --> not used

protected:

    // =============== generation ================
    /*!
     * @brief generates cellsLayers, ECM cells, organ cells, blood system, and representation
     */
    void generate();

    /*!
     * @brief initialises parameters from a config file
     */
    void reloadConfig();

    /*!
     * @brief initialises organ texture with vertexes
     */
    void initOrganTexture();

    /*!
     * \brief creates organ fragment by adding organ cells in specific bounds
     */
    void createOrgan();

    // ========== blood system functions ===========
    /*!
     * \brief generates the entire blood system (artery + capillaries)
     */
    void createBloodSystem(bool generateCapillaries = true);

    /*!
     * @brief generates a single capillary from a specified position and general growth direction
     */
    virtual void generateCapillaryFromPosition(CellCoord &current_position , CellCoord dir);

    /*!
     * @brief generates a single capillary cell using specific parameters
     * @param specified position
     * @param dir : general direction
     * @param nbCells : counter for number of cells already created
     * @param maxLength : max number of cells in a capillary
     */
    virtual void generateCapillaryOneStep(CellCoord &current_position, const CellCoord& dir, int& nbCells, const int& maxLength);

    // ========== cell type management and position ===========
    /*!
     * @brief sets cell layer to appropriate type according to specified kind and position
     */
    virtual void updateCellsLayer(const CellCoord& pos, Kind kind);

private:
    int nbCells_;
    float cellSize_;
    sf::RenderTexture organTexture_;
    std::vector<std::vector<CellsLayer*>> cellsLayers_;
    std::vector <sf::Vertex> bloodVertexes_;
    std::vector <sf::Vertex> organVertexes_;
    std::vector <sf::Vertex> organCancerVertexes_;
    std::vector <sf::Vertex> concentrationVertexes_;
    SubstanceId currentSubst_ = GLUCOSE; // substance observée en vue concentration
    double deltaGlucose_;
    double deltaBromo_;
    double deltaVGEF_;
};

