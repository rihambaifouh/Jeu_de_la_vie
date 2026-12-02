#ifndef EcrivainGrille_h
#define EcrivainGrille_h

#include <string>
#include "composants/Grille.h"

class EcrivainGrille
{
public:
    void enregistrer(const Grille &grille, const std::string &chemin) const;
};

#endif