#include <Env/TumoralCell.hpp>
#include <Env/Organ.hpp>

double TumoralCell::getFractUptake() const {
    return getAppConfig().cancer_fract_uptake;
}

double TumoralCell::getGlycolysisKm() const {
    return getAppConfig().cancer_km_glycolysis;
}

double TumoralCell::getGlycolysisVmax() const {
    return getAppConfig().cancer_km_max_glycolysis;
}


double TumoralCell::getFractGlu() const {
    return getAppConfig().cancer_glucose_usage;
}

double TumoralCell::ATPSynthesis() {
    //retuurns just the rate of energy production of the glycolysis cycle
    return GlycolysisRate();
}

bool TumoralCell::canDivide() const {
    return (getAppConfig().cancer_division_energy<atp_)&&(N<counter);
}

void TumoralCell::everythingHasAPrice() {
    atp_-=getAppConfig().cancer_division_energy;
}

double TumoralCell::setNumberofCycles() {
    return uniform(getAppConfig().cancer_time_next_division, getAppConfig().cancer_time_next_division + getAppConfig().cancer_range_next_division);
}

void TumoralCell::multiply(){
    setCancerAtCoord(target());
}

bool TumoralCell::positionCondition(const CellCoord& pos) const{
    return !(isOut(pos));
}

std::vector<CellCoord> TumoralCell::listofNeighbors() const{
    std::vector<CellCoord> coo;
    for(int i(getPos().x - getAppConfig().cancer_range_next_division); i <= getPos().x + getAppConfig().cancer_range_next_division; i++)
    {
        for(int j(getPos().y - getAppConfig().cancer_range_next_division); j <= getPos().y + getAppConfig().cancer_range_next_division; j++)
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
