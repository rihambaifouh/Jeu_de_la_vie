#include "composants/etats/Vivante.h"
#include "composants/etats/Morte.h"

bool Vivante::estVivante() const {
    return true;
}

std::unique_ptr<EtatCellule> Vivante::etatSuivant(const RegleEvolution& regle,
                                                  std::size_t voisinesVivantes) const {
    if (regle.calculerEtatSuivant(true, voisinesVivantes)) {
        return std::make_unique<Vivante>();
    }
    return std::make_unique<Morte>();
}

std::unique_ptr<EtatCellule> Vivante::clone() const {
    return std::make_unique<Vivante>();
}