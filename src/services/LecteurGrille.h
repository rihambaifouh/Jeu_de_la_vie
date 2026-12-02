#ifndef LecteurGrille_h
#define LecteurGrille_h

#include <string>
#include "composants/Grille.h"
#include "composants/ModeVoisinage.h"

class LecteurGrille
{
public:
    Grille charger(const std::string &chemin, ModeVoisinage mode) const;
};

#endif