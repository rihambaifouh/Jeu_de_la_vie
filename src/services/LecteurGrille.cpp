#include "services/LecteurGrille.h"
#include "composants/etats/Vivante.h"

#include <fstream>
#include <stdexcept>
#include <string>

Grille LecteurGrille::charger(const std::string &chemin, ModeVoisinage mode) const
{
    std::ifstream fichier(chemin);
    if (!fichier)
    {
        throw std::runtime_error("impossible d'ouvrir le fichier " + chemin);
    }

    long lignes = 0;
    long colonnes = 0;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0)
    {
        throw std::runtime_error("la premiere ligne doit contenir deux entiers positifs");
    }

    Grille grille(static_cast<std::size_t>(lignes), static_cast<std::size_t>(colonnes), mode);

    for (long i = 0; i < lignes; ++i)
    {
        for (long j = 0; j < colonnes; ++j)
        {
            int valeur = 0;
            if (!(fichier >> valeur))
            {
                throw std::runtime_error("la matrice est incomplete");
            }
            if (valeur != 0 && valeur != 1)
            {
                throw std::runtime_error("la matrice ne doit contenir que des 0 et des 1");
            }
            if (valeur == 1)
            {
                grille.obtenirCellule(i, j).definirEtat(std::make_unique<Vivante>());
            }
        }
    }

    // Il ne doit rien rester apres la matrice
    std::string reste;
    if (fichier >> reste)
    {
        throw std::runtime_error("la matrice contient plus de valeurs que la taille indiquee");
    }

    return grille;
}