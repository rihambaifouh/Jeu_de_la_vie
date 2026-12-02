#ifndef RegleConway_h
#define RegleConway_h

#include "composants/regles/RegleEvolution.h"

class RegleConway : public RegleEvolution
{
public:
    bool calculerEtatSuivant(bool estVivante,
                             std::size_t voisinesVivantes) const override;
};

#endif