/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <Utility/Utility.hpp>
// #include <Env/CellsLayer.hpp>


class CellsLayer;

class Organ
{
public:
    Organ(bool generation)
    {
        if (generation)
        {
            generate();
        }
    }
    void update();
    void drawOn(sf::RenderTarget& target);

    double getWidth() const;
    double getHeight() const;

    //Mettre à jour la représentation graphique
    void updateRepresentation(bool updateNeeded = true);

    //To be coded in later parts
    virtual void updateRepresentationAt(const CellCoord& cll) ;

    bool isOut(const CellCoord& ) const;

    virtual CellCoord toCellCoord(const Vec2d& pos) const;

    enum class Kind : short { ECM, Organ, Artery, Capillary }; // to access : Organ::Kind::ECM

    void drawRepresentation();

    virtual ~Organ();

    void generateArtery(int leftCoord, int rightCoord);

    void generateCapillariesOnSide(sf::Vector2i dir, int startCoord);

    bool evaluateBloodPosition(sf::Vector2i pos) const;

    void setTransparency(const std::vector<std::size_t>& indexes, int index, int orgNum, int bloodNum);

    // evaluates if good direction according to position
    // bool evaluateBloodPositionOnSide(sf::Vector2i current_p, bool isLeft, int startCoord) const;
    std::vector<std::vector<CellsLayer*>> getCellsLayers(){
        return cellsLayers_;
    }

protected:
    // generates ecm organ cells
    void generate();

    // Initialiser les éléments paramétrables depuis un fichier de configuration
    void reloadConfig();

    // Initializes organTexture_ attribute
    // Initializes bloodVertexes_ and organvertexes_
    void initOrganTexture();

    // Creates the organ fragment
    // to be coded later
    void createOrgan();

    // Creates the blood system (artery + capillaries)
    void createBloodSystem(bool generateCapillaries = true);

    // sets cell layer to appropriate type according to specified kind
    virtual void updateCellsLayer(const CellCoord& pos, Kind kind);

    // creates the entire capillary using generateCapillaryOneStep
    virtual void generateCapillaryFromPosition(CellCoord &current_position , CellCoord dir);

    // creates one capillary cell
    virtual void generateCapillaryOneStep(CellCoord &current_position, const CellCoord& dir, int& nbCells, const int& maxLength);

    //std::vector<CellsLayer*> getCellsLayerWithinR(CellCoord& bloodcellpos);



private:
    int nbCells_;
    float cellSize_;
    sf::RenderTexture organTexture_;
    std::vector<std::vector<CellsLayer*>> cellsLayers_;
    std::vector <sf::Vertex> bloodVertexes_;
    std::vector <sf::Vertex> organVertexes_;
};
