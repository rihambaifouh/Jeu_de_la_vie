#include "composants/Cellule.h"
#include "composants/etats/Morte.h"

Cellule::Cellule() : etat(std::make_unique<Morte>())
{
}

Cellule::Cellule(const Cellule &autre) : etat(autre.etat->clone())
{
}

Cellule &Cellule::operator=(const Cellule &autre)
{
    if (this != &autre)
    {
        etat = autre.etat->clone();
    }
    return *this;
}

bool Cellule::estVivante() const
{
    return etat->estVivante();
}

std::unique_ptr<EtatCellule> Cellule::calculerEtatSuivant(const RegleEvolution &regle,
                                                          std::size_t voisinesVivantes) const
{
    return etat->etatSuivant(regle, voisinesVivantes);
}

void Cellule::definirEtat(std::unique_ptr<EtatCellule> nouvelEtat)
{
    etat = std::move(nouvelEtat);
}