#include <Env/Substance.hpp>

bool Substance::isNull() const
{
    return (substance_fractions_[0]*total_concentration_<SUBSTANCE_PRECISION)&&(substance_fractions_[1]*total_concentration_<SUBSTANCE_PRECISION)&&(substance_fractions_[2]*total_concentration_<SUBSTANCE_PRECISION);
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
    if ((0<=index)&&(index<3)){
        return substance_fractions_[index]*total_concentration_;
    }
    else{
        return -1;
    }

}


std::ostream& Substance::display(std::ostream& sortie) const
{

    sortie << "[VGEF] : "<< substance_fractions_[2]*total_concentration_ << std::endl;
    sortie << "[GLUCOSE] : "<< substance_fractions_[0]*total_concentration_ << std::endl;
    sortie << "[BROMOPYRUVATE] : "<< substance_fractions_[1]*total_concentration_ << std::endl;
    return sortie;
}

std::ostream& operator<<(std::ostream& sortie, Substance const& s)
{
    return s.display(sortie);
}

bool operator==(Substance const& sub1, Substance const& sub2)
{
    return (isEqual(sub1.getFractVGEF()*sub1.getTotalConcentration(),sub2.getFractVGEF()*sub2.getTotalConcentration(),SUBSTANCE_PRECISION))&&(isEqual(sub1.getFractGlucose()*sub1.getTotalConcentration(),sub2.getFractGlucose()*sub2.getTotalConcentration(),SUBSTANCE_PRECISION))&&(isEqual(sub1.getFractInhibitor()*sub1.getTotalConcentration(),sub2.getFractInhibitor()*sub2.getTotalConcentration(),SUBSTANCE_PRECISION));
}

bool operator!=(Substance const& sub1, Substance const& sub2)
{
    return !(sub1==sub2);
}

Substance& Substance::operator+=(const Substance& s)
{
    double Glucosequant, VGEFquant, Bromoquant;
    Glucosequant = std::min(getAppConfig().substance_max_value,substance_fractions_[0]*total_concentration_ + s.getFractGlucose()*s.getTotalConcentration());
    Bromoquant = std::min(getAppConfig().substance_max_value,substance_fractions_[1]*total_concentration_ + s.getFractInhibitor()*s.getTotalConcentration());
    VGEFquant = std::min(getAppConfig().substance_max_value,substance_fractions_[2]*total_concentration_ + s.getFractVGEF()*s.getTotalConcentration());

    total_concentration_=Glucosequant+Bromoquant+VGEFquant;
    if (total_concentration_>SUBSTANCE_PRECISION)
    {
        substance_fractions_[0]=Glucosequant/total_concentration_;
        substance_fractions_[1]=Bromoquant/total_concentration_;
        substance_fractions_[2]=VGEFquant/total_concentration_;
    }
    else
    {
        total_concentration_=0;
        substance_fractions_={0,0,0};
    }

    return *this;
}

Substance& Substance::operator-=(const Substance& s){
    double Glucosequant, VGEFquant, Bromoquant;
    Glucosequant = substance_fractions_[0]*total_concentration_-s.getFractGlucose()*s.getTotalConcentration();
    if (Glucosequant<SUBSTANCE_PRECISION){
        Glucosequant=0;
    }
    Bromoquant = substance_fractions_[1]*total_concentration_-s.getFractInhibitor()*s.getTotalConcentration();
    if (Bromoquant<SUBSTANCE_PRECISION){
        Bromoquant=0;
    }
    VGEFquant = substance_fractions_[2]*total_concentration_-s.getFractVGEF()*s.getTotalConcentration();
    if (VGEFquant<SUBSTANCE_PRECISION){
        VGEFquant=0;
    }
    total_concentration_=Glucosequant+Bromoquant+VGEFquant;

    if (total_concentration_>SUBSTANCE_PRECISION){
        substance_fractions_[0]=Glucosequant/total_concentration_;
        substance_fractions_[1]=Bromoquant/total_concentration_;
        substance_fractions_[2]=VGEFquant/total_concentration_;
    }
    else{
        total_concentration_=0;
        substance_fractions_ ={0,0,0};
    }
    return *this;
}

void Substance::update(SubstanceId subId, double c) {
    double Glucosequant,Bromoquant,VGEFquant;

    if (c<EPSILON){c=0;}

    Glucosequant = substance_fractions_[0]*total_concentration_;
    Bromoquant = substance_fractions_[1]*total_concentration_;
    VGEFquant = substance_fractions_[2]*total_concentration_;

    std::array<double,3> quantities({Glucosequant,Bromoquant,VGEFquant});

    quantities[subId]=std::min(c*quantities[subId],getAppConfig().substance_max_value);

    total_concentration_=quantities[0]+quantities[1]+quantities[2];

    if (total_concentration_>SUBSTANCE_PRECISION){
        substance_fractions_[0]=quantities[0]/total_concentration_;
        substance_fractions_[1]=quantities[1]/total_concentration_;
        substance_fractions_[2]=quantities[2]/total_concentration_;
    }
    else{
        total_concentration_=0;
        substance_fractions_={0,0,0};
    }
}

void Substance::uptakeOnGradient(double fraction, Substance& receiver, SubstanceId id)
{
    if (total_concentration_*substance_fractions_[id]>SUBSTANCE_PRECISION)
    {
        double taken = total_concentration_*substance_fractions_[id]*fraction;
        double ratio = (taken+receiver[id])/receiver[id];
        update(id,(1-fraction));
        receiver.update(id,ratio);
    }
}

Substance operator*(Substance& s,const double c){
    s.update(GLUCOSE,c);
    s.update(BROMOPYRUVATE,c);
    s.update(VGEF,c);
    return s;
}

// TO BE COMPLETED
