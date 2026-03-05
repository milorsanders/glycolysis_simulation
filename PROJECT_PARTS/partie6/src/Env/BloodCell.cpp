#include <Env/BloodCell.hpp>
#include <cmath>
#include <Env/Organ.hpp>

BloodCell::BloodCell(CellsLayer* layer,TypeBloodCell tp):Cell(layer),type(tp){}

void BloodCell::update(sf::Time dt)
{
    if(type==CAPILLARY)
    {
        CellCoord bloodCoord(getPos());
        int maxRadius = getAppConfig().substance_diffusion_radius;

        // for cells in square
        for(int i(bloodCoord.x - maxRadius); i < bloodCoord.x + maxRadius; ++i)
        {
            for(int j(bloodCoord.y - maxRadius); j < bloodCoord.y + maxRadius; ++j)
            {
                // set concentration to base level
                setSub();
                CellCoord coord(j,i);
                //if inside organ view
                if(not isOut(coord))
                {
                    //calculate r
                    double r = (Vec2d(i,j) - bloodCoord).length();

                    //give the required amount of substance to the cellSub_ of the targeted cellsLsayer and reduces the concentration of this layer
                    Substance C = *getSubst() * (0.5*(1 - erf(r/sqrt(4*getAppConfig().substance_diffusion_constant*dt.asSeconds()))));
                    takefromCell(C);
                    updateCellsLayerAt(coord,C);
                }
            }
        }
    }
}
