#ifndef CELLULE_H
#define CELLULE_H

#include <memory>
#include <cstddef>
#include "EtatCellule.h"
#include "RegleEvolution.h"

class Cellule
{
private:
    std::unique_ptr<EtatCellule> etat;

public:
    Cellule();

    Cellule(std::unique_ptr<EtatCellule> etat);

    Cellule(const Cellule &autre);

    Cellule &operator=(const Cellule &autre);

    bool estVivante() const;

    std::unique_ptr<EtatCellule> calculerEtatSuivant(
        const RegleEvolution &regle,
        std::size_t voisinesVivantes) const;

    void definirEtat(std::unique_ptr<EtatCellule> nouvelEtat);
};

#endif