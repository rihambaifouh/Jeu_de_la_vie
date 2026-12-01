#ifndef ETATCELLULE_H
#define ETATCELLULE_H

#include <memory>
#include <cstddef>
#include "RegleEvolution.h"

class EtatCellule
{
public:
    virtual ~EtatCellule() = default;

    virtual bool estVivante() const = 0;

    virtual std::unique_ptr<EtatCellule> etatSuivant(const RegleEvolution &regle,
                                                     std::size_t voisinesVivantes) const = 0;

    virtual std::unique_ptr<EtatCellule> clone() const = 0;
};

#endif