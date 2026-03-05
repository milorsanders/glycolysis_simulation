#include<Env/Lab.hpp>
#include<Application.hpp>

unsigned int Lab::maxCageNumber() const
{
    double minsize = std::max(2*getAppConfig().hamster_size,getAppConfig().simulation_lab_min_box_size);
    return (unsigned int) getAppConfig().simulation_lab_size/minsize;
}

void Lab::makeBoxes(unsigned int nbCagesPerRow)
{
    if (nbCagesPerRow==0) // <= 0 would maybe be better ?
    {
        throw std::invalid_argument("Number of cages per row cannot be zero.");
    }

    for (auto& line : lab_) {
        for (auto pointercage : line) {
            delete pointercage;
        }
    }
    lab_.clear();

    std::vector<Cage*> temp;
    double boxsize = getAppConfig().simulation_lab_size/nbCagesPerRow;
    for (unsigned int i(0);i<nbCagesPerRow;i++){
        for (unsigned int j(0); j<nbCagesPerRow;j++){
            temp.push_back(new Cage({(2*j+1)*boxsize/2,(2*i+1)*boxsize/2},boxsize,boxsize,0.05*boxsize/2));
        }
        lab_.push_back(temp);
        temp.clear();
    }
}

//! added nullPtr and pelletPtr//hamsterPtr(nullptr), pelletPtr(nullptr)
Lab::Lab()

{
    makeBoxes(getAppConfig().simulation_lab_nb_boxes);
}

unsigned int Lab::getNbCagesPerRow() const
{
    return lab_.size();
}

void Lab::addCageToRow()
{
    if (getNbCagesPerRow()<=maxCageNumber())
    {
        for (auto& quidam : entities_) {
            if (quidam != nullptr){
                quidam.release();
            }
        }
        entities_.clear();
        int n =getNbCagesPerRow()+1;
        makeBoxes(n);
    }
}

void Lab::removeCageFromRow()
{
    if (getNbCagesPerRow()>1)
    {
        for (auto& quidam : entities_) {
            if (quidam != nullptr){
                quidam.release();
            }
        }
        entities_.clear();
        makeBoxes(getNbCagesPerRow()-1);
    }
}

void Lab::update(sf::Time dt)
{
    // faire évoluer le contenu des cages au cours du temps

    //! added

    // update of hamster
    /// make a updateEntity function ?
    /*
    if(hamsterPtr)
    {
        hamsterPtr->updateAge(dt);
        // possible death of hamster
        if(hamsterPtr->hasDied())
        {
            hamsterPtr = nullptr;
        }
    }

    // similar to hamster
    if(pelletPtr)
    {
        pelletPtr->updateAge(dt);
        if(pelletPtr->hasDied())
        {
            pelletPtr = nullptr;
        }
    }
    */
    //!
    for (auto & quidam : entities_) {
        if(quidam){
            quidam->updateAge(dt);
            if(quidam->hasDied())
            {
                quidam = nullptr;
            }

        }
    }
}

void Lab::drawOn(sf::RenderTarget& targetWindow)
{
    for (const auto& line : lab_)
    {
        for (const auto& pointercage : line)
        {
            pointercage->draw(targetWindow);
        }
    }

    //! added

    Vec2d center = Vec2d(getAppConfig().simulation_lab_size / 2.0, getAppConfig().simulation_lab_size / 2.0);

    // checks if hamsterPtr points on hamster and draws it
    /// make a function to display entities --> maybe at later steps? (when we'll have a vector of different entities?)
    /*
    if(hamsterPtr)
    {
        // Resets position to center if not in lab (not required)
        if(not inLab(hamsterPtr->getPosition()))
        {
            hamsterPtr->setPosition(center);
        }
        hamsterPtr->drawOn(targetWindow);
    }

    // Similar to hamster display
    if(pelletPtr)
    {
        if(not inLab(pelletPtr->getPosition()))
        {
            pelletPtr->setPosition(center);
        }

    }
    */
    //!
    for (auto const & quidam : entities_) {
        if (quidam != nullptr){
            if(not inLab(quidam->getPosition()))
            {
                quidam->setPosition(center);
            }
            quidam->drawOn(targetWindow);
        }
    }

}


void Lab::reset(bool intern)
{
    //! added
    // hamsters and pellets are deleted in both cases anyways
    // I guess I could make a function to delete entitites ?
    //if(hamsterPtr)
    //{
    //    delete hamsterPtr;
    //    hamsterPtr = nullptr;
    //}
    //if(pelletPtr)
    //{
    //    delete pelletPtr;
    //    pelletPtr = nullptr;
    //}
    //!
    for (auto& quidam : entities_) {
        if (quidam != nullptr){
            quidam.release();
        }
    }
    entities_.clear();

    if(intern)
    {
        makeBoxes(getAppConfig().simulation_lab_nb_boxes);
    }
    /* not needed
    else
    {

    }*/
}

//! =============== new functions ===============

bool Lab::inLab(const Vec2d& position) const
{
    return (position.x() < getAppConfig().simulation_lab_size) && (position.y() < getAppConfig().simulation_lab_size)&&(0<position.x())&&(0<position.y());
}

bool Lab::addEntity(Entity* newentity){
    if (newentity!=nullptr){
        entities_.push_back(std::unique_ptr<Entity>(newentity));
        return true;
    }
    else{
        return false;
    }
}

bool Lab::addAnimal(Hamster* newHamsterPtr)
{
    if(newHamsterPtr == nullptr)
    {
        return false;
    }
    else
    {
        addEntity(newHamsterPtr);
        return true;
    }
}

bool Lab::addFood(Pellets* newPelletPtr)
{
    if(newPelletPtr == nullptr)
    {
        return false;
    }
    else
    {
        addEntity(newPelletPtr);
        return true;
    }
}

//! ===============  ===============

