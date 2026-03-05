#include <Env/Substance.hpp>


Substance::Substance(double VGEF, double Glucose, double Bromopyruvate)
{
    // if a the quantity from the input is smaller than SUBSTANCE_PRECISION we set the quantity of the substance to zero
    if (Glucose<SUBSTANCE_PRECISION)
    {
        Glucose=0;
    }
    // otherwise we set the quantity of the substance to the minimum between the quantity from the input and the max_value of substance
    else
    {
        Glucose = std::min(Glucose,getAppConfig().substance_max_value);
    }

    if (Bromopyruvate<SUBSTANCE_PRECISION)
    {
        Bromopyruvate=0;
    }
    else
    {
        Bromopyruvate = std::min(Bromopyruvate,getAppConfig().substance_max_value);
    }

    if (VGEF<SUBSTANCE_PRECISION)
    {
        VGEF=0;
    }
    else
    {
        VGEF = std::min(VGEF,getAppConfig().substance_max_value);
    }

    // we set the total concentration to the sum of the substances

    total_concentration_= Glucose+Bromopyruvate+VGEF;

    // if the total concentration is greater than zero
    if (total_concentration_>0)
    {
        // we set the fractions
        substance_fractions_[0]=Glucose/total_concentration_;
        substance_fractions_[1]=Bromopyruvate/total_concentration_;
        substance_fractions_[2]=VGEF/total_concentration_;
    }
    else
    {
        // otherwise we set the fractions to zero
        substance_fractions_ = {0,0,0};
    }
}

bool Substance::isNull() const
{
    // substance fractions times quantities gives the quantities
    // if all quantities are smaller than substance precision, isNull returns true and otherwise false
    return (substance_fractions_[0]*total_concentration_<SUBSTANCE_PRECISION)
           &&(substance_fractions_[1]*total_concentration_<SUBSTANCE_PRECISION)
           &&(substance_fractions_[2]*total_concentration_<SUBSTANCE_PRECISION);
}

double Substance::getFractGlucose() const
{
    return substance_fractions_[0];
}

double Substance::getFractInhibitor() const
{
    return substance_fractions_[1];
}

double Substance::getFractVGEF() const
{
    return substance_fractions_[2];
}

double Substance::getTotalConcentration() const
{
    return total_concentration_;
}

double Substance::operator[](const SubstanceId index) const
{
    if ((0<=index)&&(index<3))
    {
        return substance_fractions_[index]*total_concentration_;
    }
    else
    {
        return -1;
    }
}

void Substance::update(SubstanceId subId, double c)
{
    double Glucosequant,Bromoquant,VGEFquant;

    //check if c is smalller than epsilon and if it is we set it to 0
    if (c<EPSILON)
    {
        c=0;
    }

    // creates an array of the quanties of substances in the substance and the place of each substance in the array is equal to its number in the enumeration
    Glucosequant = substance_fractions_[0]*total_concentration_;
    Bromoquant = substance_fractions_[1]*total_concentration_;
    VGEFquant = substance_fractions_[2]*total_concentration_;

    std::array<double,3> quantities({Glucosequant,Bromoquant,VGEFquant});

    // we multiply the quantity of the substance specipied by subId by c
    quantities[subId] = c*quantities[subId];
    if (c*quantities[subId]<SUBSTANCE_PRECISION)
    {
        quantities[subId] =0;
    }

    // set new total concentration
    total_concentration_ = quantities[0]+quantities[1]+quantities[2];

    // reset the fractions based on the new total concentration and the modified quantities vector
    if (total_concentration_>=SUBSTANCE_PRECISION)
    {
        substance_fractions_[0] = quantities[0]/total_concentration_;
        substance_fractions_[1] = quantities[1]/total_concentration_;
        substance_fractions_[2] = quantities[2]/total_concentration_;
    }
    else
    {
        total_concentration_ = 0;
        substance_fractions_ = {0,0,0};
    }
}

void Substance::uptakeOnGradient(double fraction, Substance& receiver, SubstanceId id)
{
    //if the quantity of the taken substance is greater than substance precision and the fraction is between 0 and 1
    if ((total_concentration_*substance_fractions_[id]>=SUBSTANCE_PRECISION)&&(fraction<=1)&&(0<=fraction))
    {
        //this is the taken quantity
        double taken = total_concentration_*substance_fractions_[id]*fraction;

        //we create a substance temp with the quantity designated by id set to the taken quantity and the rest equal to zero
        std::array<double,3> quantities({0,0,0});
        quantities[id]=taken;
        Substance temp(quantities[VGEF],quantities[GLUCOSE],quantities[BROMOPYRUVATE]);

        //This operation is equivalent to multiplying the substance by (1-fraction) since we reduce it by fraction (thought for other implementation)
        //update(id,(1-fraction));

        //we substract temp from this
        (*this)-=temp;
        //we add temp to the receiver
        receiver += temp;
    }
}

std::ostream& Substance::display(std::ostream& sortie) const
{
    sortie << "[VGEF] : "<< substance_fractions_[2]*total_concentration_ << std::endl;
    sortie << "[GLUCOSE] : "<< substance_fractions_[0]*total_concentration_ << std::endl;
    sortie << "[BROMOPYRUVATE] : "<< substance_fractions_[1]*total_concentration_ << std::endl;
    return sortie;
}

Substance& Substance::operator+=(const Substance& s)
{
    //We set the values to the minimum between max substance and the sum of the quantities of the two sumbstances
    double Glucosequant, VGEFquant, Bromoquant;
    Glucosequant = std::min(getAppConfig().substance_max_value,substance_fractions_[0]*total_concentration_ + s.getFractGlucose()*s.getTotalConcentration());
    Bromoquant = std::min(getAppConfig().substance_max_value,substance_fractions_[1]*total_concentration_ + s.getFractInhibitor()*s.getTotalConcentration());
    VGEFquant = std::min(getAppConfig().substance_max_value,substance_fractions_[2]*total_concentration_ + s.getFractVGEF()*s.getTotalConcentration());
    //set total concentratiom
    total_concentration_=Glucosequant+Bromoquant+VGEFquant;

    //We set the fractions if total conccentration is greater or equal to substance precision
    if (total_concentration_>=SUBSTANCE_PRECISION)
    {
        //set fractions if total concentration
        substance_fractions_[0]=Glucosequant/total_concentration_;
        substance_fractions_[1]=Bromoquant/total_concentration_;
        substance_fractions_[2]=VGEFquant/total_concentration_;
    }
    else
    {
        //Else set to zero
        total_concentration_=0;
        substance_fractions_={0,0,0};
    }

    return *this;
}

Substance& Substance::operator-=(const Substance& s)
{
    double Glucosequant, VGEFquant, Bromoquant;

    // if the quantities are less than substance precision they are set to zero else they are left as is
    Glucosequant = substance_fractions_[0]*total_concentration_-s.getFractGlucose()*s.getTotalConcentration();
    if (Glucosequant<SUBSTANCE_PRECISION)
    {
        Glucosequant=0;
    }
    Bromoquant = substance_fractions_[1]*total_concentration_-s.getFractInhibitor()*s.getTotalConcentration();
    if (Bromoquant<SUBSTANCE_PRECISION)
    {
        Bromoquant=0;
    }
    VGEFquant = substance_fractions_[2]*total_concentration_-s.getFractVGEF()*s.getTotalConcentration();
    if (VGEFquant<SUBSTANCE_PRECISION)
    {
        VGEFquant=0;
    }
    total_concentration_=Glucosequant+Bromoquant+VGEFquant;

    // we set the fractions if total conccentration is greater or equal to substance precision
    if (total_concentration_>=SUBSTANCE_PRECISION)
    {
        substance_fractions_[0] = Glucosequant/total_concentration_;
        substance_fractions_[1] = Bromoquant/total_concentration_;
        substance_fractions_[2] = VGEFquant/total_concentration_;
    }
    else
    {
        // otherwise everything is set to zero
        total_concentration_ = 0;
        substance_fractions_ = {0,0,0};
    }
    return *this;
}

std::ostream& operator<<(std::ostream& sortie, Substance const& s)
{
    return s.display(sortie);
}

bool operator==(Substance const& sub1, Substance const& sub2)
{
    // for all substances checks if quantities in sub1 and sub2 are equal with isEqual method
    return (isEqual(sub1.getFractVGEF()*sub1.getTotalConcentration(),sub2.getFractVGEF()*sub2.getTotalConcentration(),SUBSTANCE_PRECISION))
           &&(isEqual(sub1.getFractGlucose()*sub1.getTotalConcentration(),sub2.getFractGlucose()*sub2.getTotalConcentration(),SUBSTANCE_PRECISION))
           &&(isEqual(sub1.getFractInhibitor()*sub1.getTotalConcentration(),sub2.getFractInhibitor()*sub2.getTotalConcentration(),SUBSTANCE_PRECISION));
}

bool operator!=(Substance const& sub1, Substance const& sub2)
{
    return !(sub1==sub2);
}

Substance operator*(Substance& s,const double c)
{
    //this is equivalent to multiplying each substance by c
    s.update(GLUCOSE,c);
    s.update(BROMOPYRUVATE,c);
    s.update(VGEF,c);
    return s;
}

