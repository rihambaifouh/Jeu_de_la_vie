#include "composants/etats/Morte.h"
#include "composants/etats/Vivante.h"

bool Morte::estVivante() const {
    return false;
}

std::unique_ptr<EtatCellule> Morte::etatSuivant(const RegleEvolution& regle,
                                                std::size_t voisinesVivantes) const {
    if (regle.calculerEtatSuivant(false, voisinesVivantes)) {
        return std::make_unique<Vivante>();
    }
    return std::make_unique<Morte>();
}

std::unique_ptr<EtatCellule> Morte::clone() const {
    return std::make_unique<Morte>();
}