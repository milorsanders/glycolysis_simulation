#include <Env/OrganCell.hpp>
#include <cmath>
#include <Env/Organ.hpp>


bool OrganCell::isOutOfLuck() const{
    return (atp_<0);
}

double OrganCell::getFractUptake() const {
    return getAppConfig().organ_fract_uptake;
}

double OrganCell::getKrebsKm() const {
    return getAppConfig().organ_km_krebs;
}

double OrganCell::getKrebsVmax() const {
    return getAppConfig().organ_km_max_krebs;
}

double OrganCell::getFractGlu() const {
    return getAppConfig().organ_glucose_usage;
}

double OrganCell::getGlycolysisKm() const {
    return getAppConfig().organ_km_glycolysis;
}

double OrganCell::getGlycolysisVmax() const {
    return getAppConfig().organ_km_max_glycolysis;
}

double OrganCell::KrebsRate() {
    double s = 0.2*getSubIdQuant(GLUCOSE);
    //reduces the concentration of glucose
    Substance a({0,0.2*getSubIdQuant(GLUCOSE),0});
    takefromCell(a);
    //returns the rate of energy production of the krebs cycle
    return (s*getKrebsVmax())/(s+getKrebsKm());
}

double OrganCell::GlycolysisRate() {
    double s = getFractGlu()*getSubIdQuant(GLUCOSE);
    double i = getSubIdQuant(BROMOPYRUVATE);
    //reduces the concentration of glucose and bromopyruvate
    Substance a({0,(getFractGlu())*getSubIdQuant(GLUCOSE),0.4*i});
    takefromCell(a);
    //returns the rate of energy production of glycolysis
    return s*getGlycolysisVmax()/(s+getGlycolysisKm()*(1+i/0.6));
}

double OrganCell::ATPSynthesis() {
    //for organcells returns sum krebs and glycolysis
    return KrebsRate()+GlycolysisRate();
}

bool OrganCell::canDivide() const{
    return (getAppConfig().organ_division_energy<atp_)&&(N<counter);
}

void OrganCell::everythingHasAPrice() {
    atp_-=getAppConfig().organ_division_cost;
}

double OrganCell::setNumberofCycles() {
    return uniform(getAppConfig().organ_time_next_division, getAppConfig().organ_time_next_division + getAppConfig().organ_range_next_division);
}

CellCoord OrganCell::target(){
    std::vector<CellCoord> coo(listofNeighbors());
    int last(coo.size()-1);
    int randomisfun = rand()%(last);
    //if not an empty vector
    if (coo.size()!=0){
        //returns a random neighbor
        return coo[randomisfun];
    }
    else{
        return getPos();
    }
}


void OrganCell::update(sf::Time dt)
{
    //takes care of division
    Expand();
    //energy production
    atp_ += ATPSynthesis()*dt.asSeconds();
    //loss of energy
    atp_ = atp_ *(1-exp(-getAppConfig().organ_decay_atp*dt.asSeconds()));
    atp_ -= uniform(getAppConfig().base_atp_usage, getAppConfig().base_atp_usage + getAppConfig().range_atp_usage);
}

bool OrganCell::positionCondition(const CellCoord& pos) const
{

    return (not isOut(pos))&&(isWithinTheConfines(pos));
}

void OrganCell::multiply()
{
    setOrganAt(target());
}

std::vector<CellCoord> OrganCell::listofNeighbors() const
{
    //creates a vector of all neighbors in which the cell could expand but not theones in the diagonals
    std::vector<CellCoord> coo;
    for(int i(getPos().x - getAppConfig().organ_range_next_division); i <= getPos().x + getAppConfig().organ_range_next_division; i++)
    {
        for(int j(getPos().y - getAppConfig().organ_range_next_division); j <= getPos().y + getAppConfig().organ_range_next_division; j++)
        {
            if (((getPos().x==i)||(getPos().y==j))){
                CellCoord coord(j,i);
                if(positionCondition(coord))
                {
                    coo.push_back(coord);
                }
            }
        }
    }
    return coo;
}


void OrganCell::Expand(){
    //increases the counter
    counter += 1;
    //if the conditions are right
    if (canDivide()){
        //multiply into a random neighboring cell
        multiply();
        //reset the counter
        counter = 0;
        //pay the price
        everythingHasAPrice();
    }
}
