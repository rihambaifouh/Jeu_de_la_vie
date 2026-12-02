#include "composants/regles/RegleConway.h"

bool RegleConway::calculerEtatSuivant(bool estVivante,
                                      std::size_t voisinesVivantes) const
{
    if (estVivante)
    {
        return voisinesVivantes == 2 || voisinesVivantes == 3;
    }
    return voisinesVivantes == 3;
}