#include <Random/Random.hpp>
#include <Utility/Vertex.hpp>
#include <Env/Organ.hpp>
#include <Application.hpp>
#include <Env/CellsLayer.hpp>
#include <Env/BloodCell.hpp>
#include <iostream>
#include <algorithm>


class CellsLayer;

Organ::~Organ()
{
    for (int i(0); i < nbCells_; ++i)
    {
        for (int j(0); j < nbCells_; ++j)
        {
            if(cellsLayers_[i][j])
            {
                delete cellsLayers_[i][j];
                cellsLayers_[i][j] = nullptr;
            }
        }
    }
}

// ========== generation ===========
void Organ::drawOn(sf::RenderTarget& target)
{
    sf::Sprite image(organTexture_.getTexture()); // transforme l'image en texture
    target.draw(image); // affiche la texture
}

void Organ::generate()
{
    reloadConfig();
    initOrganTexture();
    createOrgan();
    createBloodSystem();
    updateRepresentation();
}

void Organ::reloadConfig()
{
    nbCells_ = getAppConfig().simulation_organ_nbCells;
    cellSize_ = getWidth()/nbCells_;

    for (int i = 0; i < nbCells_; ++i)
    {
        std::vector<CellsLayer*> temp;
        for (int j = 0; j < nbCells_; ++j)
        {
            CellCoord a(j,i);
            temp.push_back(new CellsLayer(a,this));
        }

        cellsLayers_.push_back(temp);
        temp.clear();
    }
}

void Organ::initOrganTexture()
{
    double horizontalSize = nbCells_*cellSize_;
    double verticalSize = nbCells_*cellSize_;
    organTexture_.create(horizontalSize, verticalSize);

    organVertexes_ = generateVertexes(getAppConfig().simulation_organ["textures"], nbCells_, cellSize_);
    bloodVertexes_ = organVertexes_;
}

void Organ::createOrgan(){
    for (int i = 0; i < nbCells_; ++i)
    {
        for (int j = 0; j < nbCells_; ++j)
        {
            bool isInZone = (i*i + (j-nbCells_)*(j-nbCells_)<(nbCells_+1)*(nbCells_+1))&&(j*j + (i-nbCells_)*(i-nbCells_)<(nbCells_+1)*(nbCells_+1));
            if (isInZone){
                cellsLayers_[i][j]->setOrganCell();
            }
        }
    }
}


// ========== blood system functions ===========

void Organ::createBloodSystem(bool generateCapillaries)
{
    int arteryWidth(std::max(0.03 * nbCells_, 1.0)); // artery width
    int startCoordLeft(nbCells_/2.0 - arteryWidth/2.0); // left artery x coordinate
    int startCoordRight(nbCells_/2.0 + arteryWidth/2.0); // right artery x coordinate

    // artery cell generation
    generateArtery(startCoordLeft, startCoordRight);

    // capillary cell generation
    if(generateCapillaries)
    {
        generateCapillariesOnSide(sf::Vector2i(-1,0), startCoordLeft-1); // head left
        generateCapillariesOnSide(sf::Vector2i(1,0), startCoordRight+1); // head right
    }
}

void Organ::generateArtery(int leftCoord, int rightCoord)
{
    for(int i(leftCoord); i <= rightCoord; ++i)
    {
        for(int j(0); j < nbCells_; ++j) // iterating over columns
        {
            updateCellsLayer(sf::Vector2i(i, j), Kind::Artery);
        }
    }
}

// generates capillaries on one side (left or right)
void Organ::generateCapillariesOnSide(sf::Vector2i dir, int startCoord)
{
    int START_CREATION_FROM = getAppConfig().blood_creation_start;  // y-coordinate margin where capillaries aren't allowed
    int selectedCells(0);                                           // counter for number of selected capillary starts
    int NB_CAPILLARY = nbCells_/3.0 - START_CREATION_FROM;          // max number of capillaries by side
    int previousPosition(0);                                        // stores last y-coordinate where capillary was started
    int minDist = getAppConfig().blood_capillary_min_dist;          // min distance between capillary starts

    for(int j(START_CREATION_FROM); j < nbCells_; ++j) // iterates over y-coordinates
    {
        sf::Vector2i current_p(startCoord,j);
        bool oneInThree(uniform(0.0,1.0) < (1.0/3.0));

        if(oneInThree && (selectedCells <= NB_CAPILLARY) && ((j - previousPosition) > minDist) && evaluateBloodPosition(sf::Vector2i(startCoord,j)))
        {
            ++selectedCells;
            previousPosition = j;
            generateCapillaryFromPosition(current_p, dir);
        }
    }
}

// generates capillary until it stops growing
void Organ::generateCapillaryFromPosition(CellCoord &current_position, CellCoord dir)
{
    int LENGTH_CAPILLARY = (nbCells_/2) - 4; // max nb of cells in capillary
    int nbCreatedCells(0);
    int lastStepCount(0);

    updateCellsLayer(current_position, Kind::Capillary);

    bool continueGrowing = true;

    while(continueGrowing)
    {
        lastStepCount = nbCreatedCells;
        generateCapillaryOneStep(current_position, dir, nbCreatedCells, LENGTH_CAPILLARY);
        continueGrowing = (nbCreatedCells != lastStepCount); // if cell count is changing --> continue growing
    }
}

// checks if on good side --> is it needed?
/*
bool Organ::evaluateBloodPositionOnSide(sf::Vector2i current_p, bool isLeft, int startCoord) const
{
    if((isLeft && current_p.x > startCoord) || (not isLeft && current_p.x < startCoord))
    {
        return false;
    }
    else
    {
        return true;
    }
}
*/

// evaluates if a position exists first, and then if it contains a blood cell
bool Organ::evaluateBloodPosition(sf::Vector2i pos) const
{
    bool isPositionFound(not isOut((pos)));
    if(isPositionFound)
    {
        isPositionFound = !((cellsLayers_[pos.x][pos.y])->hasBloodCell());
    }
    return isPositionFound;
}

// generates single blood cell within conditions
void Organ::generateCapillaryOneStep(CellCoord &current_position, const CellCoord& dir, int& nbCells, const int& maxLength)
{
    if(nbCells < maxLength)
    {
        bool bottomPossible(evaluateBloodPosition(current_position + sf::Vector2i(0,1)));
        bool topPossible(evaluateBloodPosition(current_position + sf::Vector2i(0,-1)));
        bool dirPossible(evaluateBloodPosition(current_position + dir));

        if(bottomPossible || topPossible || dirPossible)
        {
            sf::Vector2i newDir; // set to dir by default
            bool cellFound(false);

            while(not cellFound)
            {
                double oneInSix(uniform(0.0, 1.0));
                if(oneInSix < 4.0/6.0 && dirPossible)           // to dir
                {
                    newDir = dir;
                    cellFound = true;
                }
                else if(oneInSix > 5.0/6.0 && bottomPossible)   // to bottom
                {
                    newDir = (sf::Vector2i(0, 1));
                    cellFound = true;
                }
                else if(topPossible)                            // to top
                {
                    newDir = (sf::Vector2i(0, -1));
                    cellFound = true;
                }

                if(cellFound)
                {
                    ++nbCells;
                    current_position += newDir;
                    updateCellsLayer(current_position, Kind::Capillary);
                }
            }
        }
    }
}


// ========== update functions ===========

void Organ::update()
{
    updateRepresentation(); // no change --> no update // what criteria do I use ?
    for (int i = 0; i < nbCells_; ++i)
    {
        for (int j = 0; j < nbCells_; ++j)
        {
            bool isInZone = (i*i + (j-nbCells_)*(j-nbCells_)<(nbCells_+1)*(nbCells_+1))&&(j*j + (i-nbCells_)*(i-nbCells_)<(nbCells_+1)*(nbCells_+1));
            if (isInZone){
                cellsLayers_[i][j]->update();
            }
        }
    }
}

void Organ::updateRepresentation(bool updateNeeded) // set to true by default
{
    drawRepresentation();

    if(updateNeeded)
    {
        for (int i = 0; i < nbCells_; ++i)
        {
            for (int j = 0; j < nbCells_; ++j)
            {
                updateRepresentationAt(sf::Vector2i(i, j));
            }
        }
    }
}

void Organ::drawRepresentation()
{
    organTexture_.clear(sf::Color(223,196,176));

    sf::RenderStates rs;
    auto textures = getAppConfig().simulation_organ["textures"];

    rs.texture = &getAppTexture(textures["organ cell"].toString()); // ici pour la texture liée une cellule d'organe
    organTexture_.draw(organVertexes_.data(), organVertexes_.size(), sf::Quads, rs);

    rs.texture = &getAppTexture(textures["blood cell"].toString()); // ici pour la texture liée une cellule sanguine
    organTexture_.draw(bloodVertexes_.data(), bloodVertexes_.size(), sf::Quads, rs);

    organTexture_.display();
}

void Organ::setTransparency(const std::vector<std::size_t>& indexes, int index, int bloodNum, int orgNum)
{
    bloodVertexes_[indexes[index]].color.a = bloodNum;
    organVertexes_[indexes[index]].color.a = orgNum;
}

void Organ::updateRepresentationAt(const CellCoord& cll)
{
    int x = cll.x;
    int y = cll.y;
    std::vector<std::size_t> indexes = indexesForCellVertexes(x, y, nbCells_);

    if((cellsLayers_[x][y])->hasBloodCell())
    {
        // iterates over 4 corners of vertex
        for (size_t n(0); n < indexes.size(); ++n)
        {
            setTransparency(indexes, n, 255, 0); // blood cell visible, organ cell transparent
        }
    }
    else if((cellsLayers_[x][y])->hasOrganCell())
    {
        for (size_t n(0); n < indexes.size(); ++n)
        {
            setTransparency(indexes, n, 0, 255); // blood cell transparent, organ cell visible
        }
    }
    else
    {
        for (size_t n(0); n < indexes.size(); ++n)
        {
            setTransparency(indexes, n, 0, 0); // both cells transparent
        }
    }
}


// ========== getters and utilities ===========

double Organ::getWidth() const
{
    return getAppConfig().simulation_organ_size;
}

double Organ::getHeight() const
{
    return getAppConfig().simulation_organ_size;
}


bool Organ::isOut(const CellCoord& cll) const
{
    return (cll.x>=nbCells_)||(cll.y>=nbCells_)||(cll.x<0)||(cll.y<0);
}

CellCoord Organ::toCellCoord(const Vec2d& pos) const
{
    return vec2dToCellCoord(pos,getWidth(),getHeight(),cellSize_);
}

void Organ::updateCellsLayer(const CellCoord& pos, Kind kind)
{
    switch(kind)
    {
    case Kind::ECM:
        cellsLayers_[pos.x][pos.y]->setECM();
        break;
    case Kind::Organ:
        cellsLayers_[pos.x][pos.y]->setOrganCell();
        break;
    case Kind::Artery:
        cellsLayers_[pos.x][pos.y]->setBlood(ARTERY);
        break;
    case Kind::Capillary:
        cellsLayers_[pos.x][pos.y]->setBlood(CAPILLARY);
        break;
    }
}

/*std::vector<CellsLayer*> Organ::getCellsLayerWithinR(CellCoord& bloodcellpos){
    std::vector<CellsLayer*> cellswithinr;
    for (int i = 0; i < nbCells_; ++i)
    {
        for (int j = 0; j < nbCells_; ++j)
        {
            CellCoord a = {j,i};
            CellCoord b = a-bloodcellpos;
            if (Vec2d(b).length()<getAppConfig().substance_diffusion_radius){
                cellswithinr.push_back(cellsLayers_[a.x][a.y]);
            }
        }
    }
    return cellswithinr;
}

*/


