/*
 *  POOSV 2024
 * Marco Antognini & Jamila Sam
 */

#pragma once
enum View
  {
    ORGAN=0,
    ECM,
    LAB,
    CONCENTRATION
  };

enum SubstanceId
  {
    GLUCOSE=0,
    BROMOPYRUVATE,
    VGEF,
    NB_SUBST
  };

enum TypeBloodCell
  {
    ARTERY=0,
    CAPILLARY,
    UNDEFINED
  };

enum AnimalState
{
    TARGETING_FOOD=0,   // se dirige vers la nourriture
    FEEDING,            // en train de manger (là en principe il arrête de se déplacer)
    WANDERING,          // déambule
    IDLE,               // au repos
};

