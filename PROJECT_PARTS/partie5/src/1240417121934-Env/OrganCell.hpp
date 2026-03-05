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

    virtual void update(sf::Time dt) {
        atp_ = atp_ *(1-exp(-getAppConfig().organ_decay_atp*dt.asSeconds()));
        atp_ = atp_ - uniform(getAppConfig().base_atp_usage, getAppConfig().base_atp_usage + getAppConfig().range_atp_usage);
    }

    bool isOutOfLuck(){
        return (atp_<0);
    }

private:
    double atp_=100;
};

//void OrganCell::update(sf::Time dt){
//    atp_ = atp_ *(1-pow(EPSILON,(-getAppConfig().organ_decay_atp*dt.asSeconds())));
//    atp_ = atp_ - uniform(getAppConfig().base_atp_usage, getAppConfig().base_atp_usage + getAppConfig().range_atp_usage);
//}
