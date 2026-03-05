/*!
 *  Glycolysis inhibition 2024
 *  @author: Alexandre Théocharis Jean Flusin
 *  @author: Milo Roland Sanders
 */

#pragma once

#include <Utility/Constants.hpp>
#include <Application.hpp>
#include <Utility/Utility.hpp>
#include <Types.hpp>
#include <array>
#include <algorithm>


class Substance
{
public:
    /*!
     * @brief Default constructor for Substance class
     * @details Initializes the Substance instance with zero total concentration and zero fractions of each substance
     */
    Substance() : total_concentration_(0),substance_fractions_({0,0,0}) {}

    /*!
     * @brief Parameterized constructor for Substance class
     * @details Initializes the Substance instance ensuring that concentrations are within bounds
     * @param VGEF : Concentration of VGEF
     * @param Glucose : Concentration of Glucose
     * @param Bromopyruvate : Concentration of Bromopyruvate
     */
    Substance(double VGEF, double Glucose, double Bromopyruvate);

    /*!
     * @brief Copy constructor for the Substance class
     * @details Initializes a Substance instance by copying the values from another instance
     * @param other : Another Substance instance to copy values from.
     */
    Substance(Substance const& other) = default;

    /*!
     * @brief Destructor for Substance class
     * @details Destroys the Substance instance
     */
    ~Substance() = default;

    /*!
     * @brief Checks if the Substance instance is null within certain precision
     * @returns True if fractions of all substances are less than SUBSTANCE_PRECISION, false otherwise
     */
    bool isNull() const;

    /*!
     * @brief Getters of substance fractions and total concentration
     * @returns The fraction of the compound in the Substance instance
     */
    double getFractVGEF() const;
    double getFractGlucose() const;
    double getFractInhibitor() const;
    double getTotalConcentration() const;

    /*!
     * @brief Gets the amount of a specific substance in the Substance instance
     * @param index : The index of the substance (0 for glucose, 1 for inhibitor, 2 for VGEF)
     * @returns The concentration of the specified substance in the Substance instance
     */
    double operator[](const SubstanceId index) const;

    void indexhelper(SubstanceId id, double x);

    /*!
     * @brief Updates the concentration of a specific substance in the Substance instance
     * @param subId : The index of the substance (0 for glucose, 1 for inhibitor, 2 for VGEF)
     * @param c : The new concentration of the specified substance
     */
    void update(SubstanceId subId, double c);

    /*!
     * @brief Transfers substances between two Substance instances
     * @param fraction : The fraction of substances to be transferred
     * @param receiver : The Substance instance receiving the transferred substances
     * @param id : The index of the substance (0 for glucose, 1 for inhibitor, 2 for VGEF)
     */
    void uptakeOnGradient(double fraction, Substance& receiver, SubstanceId id);

    /*!
     * @brief Displays the concentrations of all substances in the Substance instance
     * @param sortie : The output stream where the concentrations will be displayed
     * @returns The output stream with the concentrations of all substances displayed
     */
    std::ostream& display(std::ostream& sortie) const;

    /*!
     * @brief Operator = : Assignment operator for the Substance class
     * @details Assigns the values of another Substance instance to this instance
     * @param other : Another Substance instance to copy values from
     * @returns A reference to this Substance instance after assignment
     */
    Substance& operator=(Substance const& other) = default;

    /*!
     * @brief Overloads += operator to add concentrations of substances
     * @param s : The Substance instance to be added
     * @returns The updated Substance instance after addition
     */
    Substance& operator+=(const Substance&);

    /*!
     * @brief Overloads -= operator to subtract concentrations of substances
     * @param s : The Substance instance to be subtracted
     * @returns The updated Substance instance after subtraction
     */
    Substance& operator-=(const Substance&);

private:
    double total_concentration_;
    // Glucose_fraction_;
    // Bromopyruvate_fraction_;
    // VGEF_fraction_;
    std::array<double,3> substance_fractions_;
};

/*!
* @brief Overloads the << operator to output information about a Substance instance
* @param sortie : The output stream where the information will be sent
* @param s : The Substance instance to be outputted
* @returns A reference to the output stream after the operation
*/
std::ostream& operator<<(std::ostream& sortie, Substance const& s);

/*!
* @brief Overloads the == operator to check equality between two Substance instances within certain precision
* @param sub1 : The first Substance instance for comparison
* @param sub2 : The second Substance instance for comparison
* @returns True if the Substance instances are equal, false otherwise
*/
bool operator==(Substance const& sub1, Substance const& sub2);

/*!
* @brief Overloads the != operator to check inequality between two Substance instances within certain precision
* @param sub1 : The first Substance instance for comparison
* @param sub2 : The second Substance instance for comparison
* @returns True if the Substance instances are not equal, false otherwise
*/
bool operator!=(Substance const& sub1, Substance const& sub2);


/*!
* @brief Overloads the * operator to scale the concentration of a Substance instance
* @param s : The Substance instance to be scaled
* @param x : The scaling factor
* @returns The updated Substance instance after scaling
*/
Substance operator*(Substance& s,const double x);

