#include "composants/Motif.h"

#include <memory>
#include <utility>
#include "composants/etats/Vivante.h"

Motif::Motif(std::string nom, std::vector<std::pair<int, int>> cellulesVivantes)
    : nom(std::move(nom)),
      cellulesVivantes(std::move(cellulesVivantes))
{
}

void Motif::placer(Grille &grille, std::size_t ligne, std::size_t colonne) const
{
    const int nbLignes = static_cast<int>(grille.getNombreLignes());
    const int nbColonnes = static_cast<int>(grille.getNombreColonnes());

    for (const auto &position : cellulesVivantes)
    {
        int l = static_cast<int>(ligne) + position.first;
        int c = static_cast<int>(colonne) + position.second;

        if (grille.getModeVoisinage() == ModeVoisinage::TORIQUE)
        {
            l = (l % nbLignes + nbLignes) % nbLignes;
            c = (c % nbColonnes + nbColonnes) % nbColonnes;
        }
        else if (l < 0 || l >= nbLignes || c < 0 || c >= nbColonnes)
        {
            continue;
        }

        grille.obtenirCellule(static_cast<std::size_t>(l), static_cast<std::size_t>(c))
            .definirEtat(std::make_unique<Vivante>());
    }
}

const std::string &Motif::getNom() const
{
    return nom;
}

Motif Motif::planeur()
{
    return Motif("planeur", {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}});
}

Motif Motif::bloc()
{
    return Motif("bloc", {{0, 0}, {0, 1}, {1, 0}, {1, 1}});
}

Motif Motif::clignotant()
{
    return Motif("clignotant", {{0, 0}, {0, 1}, {0, 2}});
}

Motif Motif::vaisseau()
{
    // vaisseau leger (LWSS)
    return Motif("vaisseau", {{0, 1}, {0, 4}, {1, 0}, {2, 0}, {2, 4}, {3, 0}, {3, 1}, {3, 2}, {3, 3}});
}