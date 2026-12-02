#include "composants/Grille.h"

Grille::Grille(std::size_t lignes, std::size_t colonnes, ModeVoisinage mode)
    : lignes(lignes),
      colonnes(colonnes),
      modeVoisinage(mode),
      cellules(lignes, std::vector<Cellule>(colonnes))
{
}

Cellule &Grille::obtenirCellule(std::size_t ligne, std::size_t colonne)
{
    return cellules.at(ligne).at(colonne);
}

const Cellule &Grille::obtenirCellule(std::size_t ligne, std::size_t colonne) const
{
    return cellules.at(ligne).at(colonne);
}

std::size_t Grille::compterVoisinesVivantes(std::size_t ligne, std::size_t colonne) const
{
    std::size_t compteur = 0;

    for (int dl = -1; dl <= 1; ++dl)
    {
        for (int dc = -1; dc <= 1; ++dc)
        {
            if (dl == 0 && dc == 0)
            {
                continue;
            }

            long l = static_cast<long>(ligne) + dl;
            long c = static_cast<long>(colonne) + dc;
            long nbL = static_cast<long>(lignes);
            long nbC = static_cast<long>(colonnes);

            if (modeVoisinage == ModeVoisinage::TORIQUE)
            {
                l = (l + nbL) % nbL;
                c = (c + nbC) % nbC;
            }
            else if (l < 0 || l >= nbL || c < 0 || c >= nbC)
            {
                continue;
            }

            if (cellules[l][c].estVivante())
            {
                ++compteur;
            }
        }
    }

    return compteur;
}

std::size_t Grille::getNombreLignes() const
{
    return lignes;
}

std::size_t Grille::getNombreColonnes() const
{
    return colonnes;
}

ModeVoisinage Grille::getModeVoisinage() const
{
    return modeVoisinage;
}

bool Grille::estEgale(const Grille &autre) const
{
    if (lignes != autre.lignes || colonnes != autre.colonnes)
    {
        return false;
    }

    for (std::size_t i = 0; i < lignes; ++i)
    {
        for (std::size_t j = 0; j < colonnes; ++j)
        {
            if (cellules[i][j].estVivante() != autre.cellules[i][j].estVivante())
            {
                return false;
            }
        }
    }

    return true;
}

void Grille::definirModeVoisinage(ModeVoisinage mode)
{
    modeVoisinage = mode;
}