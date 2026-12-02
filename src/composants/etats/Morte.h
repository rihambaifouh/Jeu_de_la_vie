#ifndef Morte_h
#define Morte_h

#include "composants/etats/EtatCellule.h"

class Morte : public EtatCellule {
public:
    bool estVivante() const override;

    std::unique_ptr<EtatCellule> etatSuivant(const RegleEvolution& regle,
                                             std::size_t voisinesVivantes) const override;

    std::unique_ptr<EtatCellule> clone() const override;
};

#endif