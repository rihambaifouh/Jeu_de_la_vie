#include "services/EcrivainGrille.h"

#include <fstream>
#include <stdexcept>

void EcrivainGrille::enregistrer(const Grille &grille, const std::string &chemin) const
{
    std::ofstream fichier(chemin);
    if (!fichier)
    {
        throw std::runtime_error("impossible d'ecrire le fichier " + chemin);
    }

    fichier << grille.getNombreLignes() << " " << grille.getNombreColonnes() << "\n";

    for (std::size_t i = 0; i < grille.getNombreLignes(); ++i)
    {
        for (std::size_t j = 0; j < grille.getNombreColonnes(); ++j)
        {
            if (j > 0)
            {
                fichier << " ";
            }
            fichier << (grille.obtenirCellule(i, j).estVivante() ? 1 : 0);
        }
        fichier << "\n";
    }
}