/*
 *  Glycolysis inhibition 2024
 *  @authors: 
 */

#pragma once
#include <Utility/Constants.hpp>
#include <Application.hpp>
#include <Utility/Utility.hpp>
#include <Types.hpp>
#include <array>
#include <algorithm>



class Substance{

public:
    Substance()
        :total_concentration_(0),substance_fractions_({0,0,0})
    {}

    /*!
     * \brief Substance
     * \param quantity of VGEF
     * \param quantity of Glucose
     * \param quantity of Bromopyruvate
     * \ if the quantities are greater than SUBSTANCE_PRECISION and smaller than max value,fractions and total concentrations are calculated
     * \ and the substance is constructed, if less than SUBSTANCE_PRECISION value of substance is set to 0, if greater than max value is set to max value
     */
    Substance(double VGEF, double Glucose, double Bromopyruvate)
    {

        if (Glucose<SUBSTANCE_PRECISION)
        {
            Glucose=0;
        }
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

        total_concentration_= Glucose+Bromopyruvate+VGEF;

        if (total_concentration_>0){
            substance_fractions_[0]=Glucose/total_concentration_;
            substance_fractions_[1]=Bromopyruvate/total_concentration_;
            substance_fractions_[2]=VGEF/total_concentration_;
        }
        else{
            substance_fractions_ = {0,0,0};
        }

    }

    Substance(Substance const& other) = default;



    ~Substance(){}

    /*!
     * \brief isNull
     * \return true if all substances are smaller than SUBSTANCE_PRECISION
     */
    bool isNull() const;

    Substance& operator=(Substance const& other) = default;

    double getFractVGEF() const;
    double getFractGlucose() const;
    double getFractInhibitor() const;
    double getTotalConcentration() const;


    /*!
     * \brief overloaded operator []
     * \param index
     * \return the quantity of the substance (fraction*totalconcentration)
     */
    double operator[](const SubstanceId index) const;


    /*!
     * \brief update multiplies the quantity of the substance
     * \brief by a constant c and updates the fractions of each substance
     * \brief and the total concentration. Sets the quantity to zero if
     * \brief c<EPSILON. If the new total concentration<SUBSTANCE_PRECISION sets all to 0
     * \brief if c*quantity is greateer than substance_max_value sets it to substance_max_value
     * \param subId
     * \param c
     */
    void update(SubstanceId subId, double c);

    /*!
     * \brief takes a fraction of quantity of substance from this substance
     * \brief and adds it to receiver. Updates the fractions for this and receiver
     * \brief if the quantity of substance in this < SUBSTANCE_PRECISION doesnt take anything
     * \param fraction
     * \param receiver
     * \param id
     */
    void uptakeOnGradient(double fraction, Substance& receiver, SubstanceId id);

    std::ostream& display(std::ostream& sortie) const;

    Substance& operator+=(const Substance&);
    Substance& operator-=(const Substance&);

private:
    double total_concentration_;

    // the fractions of substances are stored in an array
    // The fraction of a specific substance is stored at the index that corresponds to its enumeration value
    //substance_fraction_[0]=fraction of Glucose, substance_fraction_[1]=fraction of Bromopyruvate, substance_fraction_[2]=fraction of VGEF
    std::array<double,3> substance_fractions_;
};

std::ostream& operator<<(std::ostream& sortie, Substance const& s);

bool operator==(Substance const& sub1, Substance const& sub2);
bool operator!=(Substance const& sub1, Substance const& sub2);

Substance operator*(Substance& s,const double x);

//TO BE COMPLETED

