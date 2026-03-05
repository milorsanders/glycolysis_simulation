#include <Env/Lab.hpp>
#include <Application.hpp>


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
    if (getNbCagesPerRow()<maxCageNumber())
    {
        for (auto& quidam : entities_)
        {
            if (quidam != nullptr)
            {
                quidam.release();
            }
        }
        stopTrackingAnyEntity();
        entities_.clear();
        int n = getNbCagesPerRow()+1;
        makeBoxes(n);
    }
}

void Lab::removeCageFromRow()
{
    if (getNbCagesPerRow()>1)
    {
        for (auto& quidam : entities_)
        {
            if (quidam != nullptr)
            {
                quidam.release();
            }
        }
        stopTrackingAnyEntity();
        entities_.clear();
        makeBoxes(getNbCagesPerRow()-1);
    }
}

void Lab::update(sf::Time dt)
{
    // faire évoluer le contenu des cages au cours du temps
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

    findclosestPellet();

    for (auto & quidam : entities_)
    {
        if(quidam)
        {
            quidam->update(dt);

            if(quidam->hasDied())
            {
                // from Entity typeofent() returns true for Hamsters only
                // therefore we only empty the cage when we have a dead Hamster
                if (quidam->typeofent())
                {
                    lab_[(int) (quidam->getCenter().y())*getNbCagesPerRow()/getAppConfig().simulation_lab_size][(int) (quidam->getCenter().x())*getNbCagesPerRow()/getAppConfig().simulation_lab_size]->reset();
                }
                quidam.release();
                quidam = nullptr;
            }

        }
    }

    if(tracked)
    {
        if(tracked->hasDied())
        {
            switchToView(LAB);
            stopTrackingAnyEntity();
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

    //Vec2d center = Vec2d(getAppConfig().simulation_lab_size / 2.0, getAppConfig().simulation_lab_size / 2.0);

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


    // this maneuver is once again beacause of those fancy, smart yet convaluted pointers
    // it might cost in efficiency but it seeems to work so i hesitate to fix it
    std::vector<Entity*> entities;
    for (auto& ent : entities_) {
        if (ent){
            entities.push_back(ent.get());
        }
    }

    std::list<Entity*> sorted(entities.begin(), entities.end());
    sorted.sort([](Entity* a, Entity* b) {
        return int(a->getDepth()) < int(b->getDepth());
    });

    for (auto const & quidam : sorted)
    {
        if (quidam != nullptr)
        {
            //if(not inLab(quidam->getPosition()))
            //{
            //    quidam->setPosition(center);
            //}
            quidam->drawOn(targetWindow);
        }
    }
}

void Lab::reset(bool intern)
{
    /*added
    hamsters and pellets are deleted in both cases anyways
    I guess I could make a function to delete entitites ?
    if(hamsterPtr)
    {
        delete hamsterPtr;
        hamsterPtr = nullptr;
    }
    if(pelletPtr)
    {
        delete pelletPtr;
        pelletPtr = nullptr;
    }
    */

    for (auto& quidam : entities_) {
        if (quidam != nullptr){
            // from Entity typeofent() returns true for Hamsters only
            // therefore we reset the cage Hamster when we reset the lab
            if (quidam->typeofent()){
                lab_[(int) (quidam->getCenter().y())*getNbCagesPerRow()/getAppConfig().simulation_lab_size][(int) (quidam->getCenter().x())*getNbCagesPerRow()/getAppConfig().simulation_lab_size]->reset();
            }
            quidam.release();
        }
    }
    entities_.clear();
    stopTrackingAnyEntity();

    if(intern)
    {
        makeBoxes(getAppConfig().simulation_lab_nb_boxes);
    }
}

int Lab::findrow(Entity* ent) const{
    Vec2d center = Vec2d(getAppConfig().simulation_lab_size / 2.0, getAppConfig().simulation_lab_size / 2.0);
    if(inLab(ent->getPosition()))
    {
        return (int) (ent->getCenter().y())*getNbCagesPerRow()/getAppConfig().simulation_lab_size;
    }
    else{
        ent->setPosition(center);
        return findrow(ent);
    }
}

int Lab::findcolumn(Entity* ent) const{
    Vec2d center = Vec2d(getAppConfig().simulation_lab_size / 2.0, getAppConfig().simulation_lab_size / 2.0);
    if(inLab(ent->getPosition()))
    {
        return (int) (ent->getCenter().x())*getNbCagesPerRow()/getAppConfig().simulation_lab_size;
    }
    else{
        ent->setPosition(center);
        return findcolumn(ent);
    }
}


//! =============== new functions ===============

bool Lab::inLab(const Vec2d& position) const
{
    return (position.x() < getAppConfig().simulation_lab_size) && (position.y() < getAppConfig().simulation_lab_size)&&(0<position.x())&&(0<position.y());
}

bool Lab::addEntity(Entity* newentity)
{
    Cage* box(lab_[findrow(newentity)][findcolumn(newentity)]);
    if (newentity->canBeConfinedIn(box))
    {
        newentity->adjustposition(box);
        if (newentity->typeofent())
        {
            box->addOccupant();
            newentity->setCagePtr(box);
        }
        if (newentity!=nullptr)
        {
            entities_.push_back(std::unique_ptr<Entity>(newentity));
            return true;
        }
        else
        {
            return false;
        }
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

void Lab::findclosestPellet() const{

    for (auto& hamst : entities_){
        // for every hamster in entities
        if ((hamst)&&(hamst->typeofent())){
            int cageRow((int) (hamst->getCenter().y())*getNbCagesPerRow()/getAppConfig().simulation_lab_size);
            int cageColumn((int) (hamst->getCenter().x())*getNbCagesPerRow()/getAppConfig().simulation_lab_size);
            std::vector<int>  withincage;

            // creates a vector with the position in the entities_ vector of the pellets that are within the cage of hams
            // unfortunately I cannot create a new vector of unique_ptr and that is the reason of this more complicated implementation
            int i(0);
            for (const auto& pell : entities_){

                if ((pell)&&(!pell->typeofent())){
                   if (lab_[cageRow][cageColumn]->isPositionInside(pell->getPosition())){
                        withincage.push_back(i);
                    }
                }
                i = i+1;
            }

            // if there are no pellets passes the nullptr to the setPositionClosestPellet function
            if (withincage.size()==0)
            {
                hamst->setClosestPellet(nullptr);
            }
            else
            {
                // otherwise finds the position of the closest out of all the pellets in the vector
                int i(withincage[0]);
                double dist = distance(entities_[i]->getPosition(),hamst->getPosition());
                for (unsigned int j(0); j < withincage.size(); j++)
                {
                    if (distance(entities_[withincage[j]]->getPosition(),hamst->getPosition())<dist)
                    {
                        i = withincage[j];
                        dist = distance(entities_[withincage[j]]->getPosition(),hamst->getPosition());
                    }
                }
                //passes the ptr to the setClosestPellet function
                Entity* closestpellet = entities_[i].get();
                hamst->setClosestPellet(closestpellet);
            }
            withincage.clear();
        }
    }
}

void Lab::trackAnimal(const Vec2d& trck)
{
    for (const auto& hamst : entities_)
    {
        if ((hamst)&&(hamst->typeofent()))
        {
            if (hamst->isPointInside(trck))
            {
                if (tracked)
                {
                    stopTrackingAnyEntity();
                }
                Entity* Trackedent = hamst.get();
                trackAnimal(dynamic_cast<Animal*>(Trackedent));
            }
        }
    }
}

void Lab::trackAnimal(Animal* Tracked)
{
    if(Tracked)
    {
        Tracked->setTracked(true);
        tracked = Tracked;
    }
}

bool Lab::isAnyTrackedAnimal() const
{
    if (tracked)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Lab::switchToView(View view)
{
    if (isAnyTrackedAnimal())
    {
        getApp().switchToView(view);
    }
    else if (view==LAB)
    {
        getApp().switchToView(view);
    }
}

void Lab::stopTrackingAnyEntity()
{
    if(tracked)
    {
        tracked->setTracked(false);
    }
    tracked = nullptr;
}

void Lab::updateTrackedAnimal()
{
    tracked->updateOrgan();
}

void Lab::drawCurrentOrgan(sf::RenderTarget& target)
{
    tracked->drawOrgan(target);
}

