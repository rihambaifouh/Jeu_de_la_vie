#ifndef Cellule_h
#define Cellule_h

#include <memory>
#include <cstddef>
#include "composants/etats/EtatCellule.h"
#include "composants/regles/RegleEvolution.h"

class Cellule
{
private:
    std::unique_ptr<EtatCellule> etat;

public:
    Cellule();
    Cellule(const Cellule &autre);
    Cellule &operator=(const Cellule &autre);

    bool estVivante() const;

    std::unique_ptr<EtatCellule> calculerEtatSuivant(const RegleEvolution &regle,
                                                     std::size_t voisinesVivantes) const;

    void definirEtat(std::unique_ptr<EtatCellule> nouvelEtat);
};

#endif