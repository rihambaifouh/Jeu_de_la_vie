#ifndef Vivante_h
#define Vivante_h

#include "composants/etats/EtatCellule.h"

class Vivante : public EtatCellule {
public:
    bool estVivante() const override;

    std::unique_ptr<EtatCellule> etatSuivant(const RegleEvolution& regle,
                                             std::size_t voisinesVivantes) const override;

    std::unique_ptr<EtatCellule> clone() const override;
};

#endif