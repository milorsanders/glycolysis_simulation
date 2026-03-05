#include <Env/Lab.hpp>
#include <Application.hpp>

void Lab::nextSubstance()
{
    tracked->nextSubstance();
}

void Lab::increaseCurrentSubst()
{
    tracked->updateCurrentSubst(false);
}

void Lab::decreaseCurrentSubst()
{
    tracked->updateCurrentSubst(true);
}

double Lab::getDelta(SubstanceId id)
{
    return tracked->getDelta(id);
}

SubstanceId Lab::getCurrentSubst()
{
    return tracked->getCurrentSubst();

}

unsigned int Lab::maxCageNumber() const
{
    double minsize = std::max(2*getAppConfig().hamster_size,getAppConfig().simulation_lab_min_box_size);
    return (unsigned int) getAppConfig().simulation_lab_size/minsize;
}

void Lab::makeBoxes(unsigned int nbCagesPerRow)
{
    if (nbCagesPerRow==0)
    {
        throw std::invalid_argument("Number of cages per row cannot be zero.");
    }

    // we  destroy every cage and clear the lab
    for (auto& line : lab_) {
        for (auto pointercage : line) {
            delete pointercage;
        }
    }
    lab_.clear();

    //we create the vector lab_ of cages by pushing new cages with the coordinates of their centers and their width
    //height and wall thickness as a function of boxsize the size of the box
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
                quidam.reset();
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
                quidam.reset();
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
    //finds the closest pellet
    findclosestPellet();

    for (auto & quidam : entities_)
    {
        if(quidam)
        {
            //updates every entity
            quidam->update(dt);

            //removes the dead entities and sets their pointers to nullptr
            if(quidam->hasDied())
            {
                // from Entity typeofent() returns true for Hamsters only
                // therefore we only empty the cage when we have a dead Hamster
                if (quidam->typeofent())
                {
                    lab_[(int) (quidam->getCenter().y())*getNbCagesPerRow()/getAppConfig().simulation_lab_size][(int) (quidam->getCenter().x())*getNbCagesPerRow()/getAppConfig().simulation_lab_size]->reset();
                }
                quidam.reset();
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

void Lab::drawOn(sf::RenderTarget& targetWindow) const
{
    //draws every cage in the lab
    for (const auto& line : lab_)
    {
        for (const auto& pointercage : line)
        {
            pointercage->drawOn(targetWindow);
        }
    }


    // this maneuver is once again beacause of unique pointers
    std::vector<Entity*> entities;
    for (auto& ent : entities_) {
        if (ent){
            entities.push_back(ent.get());
        }
    }

    //sorts to draw with the priority order given in DrawingPriority
    std::list<Entity*> sorted(entities.begin(), entities.end());
    sorted.sort([](Entity* a, Entity* b) {
        return int(a->getDepth()) < int(b->getDepth());
    });

    //draws the entities in the order that is given
    for (auto const & quidam : sorted)
    {
        if (quidam != nullptr)
        {
            quidam->drawOn(targetWindow);
        }
    }
}

void Lab::reset(bool intern)
{
    for (auto& quidam : entities_) {
        if (quidam != nullptr){
            // from Entity typeofent() returns true for Hamsters only
            // therefore we reset the cage Hamster when we reset the lab
            if (quidam->typeofent()){
                lab_[(int) (quidam->getCenter().y())*getNbCagesPerRow()/getAppConfig().simulation_lab_size][(int) (quidam->getCenter().x())*getNbCagesPerRow()/getAppConfig().simulation_lab_size]->reset();
            }
            quidam.reset();
        }
    }
    entities_.clear();
    stopTrackingAnyEntity();

    // intern is true we recreate the same number of cages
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
    //if not empty
    if (newentity)
    {
        //finds the cage in which we would be adding the new entity
        Cage* box(lab_[findrow(newentity)][findcolumn(newentity)]);
        //check that we can add the entity in the box
        if (newentity->canBeConfinedIn(box))
        {
            //we adjust the position if it is too close to the wall
            newentity->adjustposition(box);

            //if it is an animal then we give it knowledge of the box it is in and mark the cage as occup
            if (newentity->typeofent())
            {
                box->addOccupant();
                newentity->setCagePtr(box);
            }
            //pushes it back in the vector of entities
            entities_.push_back(std::unique_ptr<Entity>(newentity));
            return true;
        }
        else{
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
    //checks every hamster (and not nullptr)
    for (const auto& hamst : entities_)
    {
        if ((hamst)&&(hamst->typeofent()))
        {
            //checks if trck is inside of the circularbody of the hamster
            if (hamst->isPointInside(trck))
            {
                //stops tracking the previous entity if already tracking one
                if (tracked)
                {
                    stopTrackingAnyEntity();
                }
                //sets the tracked entity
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

void Lab::setCancerAt(const Vec2d& pos){
    tracked->setCancer(pos);
}

Lab::~Lab(){

   //no need for entities because of unique_ptr
    for (auto& line : lab_) {
        for (auto pointercage : line) {
            delete pointercage;
        }
    }
}
