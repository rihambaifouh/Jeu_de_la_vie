#ifndef Grille_h
#define Grille_h

#include <vector>
#include <cstddef>
#include "composants/Cellule.h"
#include "composants/ModeVoisinage.h"

class Grille
{
private:
    std::size_t lignes;
    std::size_t colonnes;
    ModeVoisinage modeVoisinage;
    std::vector<std::vector<Cellule>> cellules;

public:
    Grille(std::size_t lignes, std::size_t colonnes, ModeVoisinage mode);

    Cellule &obtenirCellule(std::size_t ligne, std::size_t colonne);
    const Cellule &obtenirCellule(std::size_t ligne, std::size_t colonne) const;

    std::size_t compterVoisinesVivantes(std::size_t ligne, std::size_t colonne) const;

    std::size_t getNombreLignes() const;
    std::size_t getNombreColonnes() const;
    ModeVoisinage getModeVoisinage() const;

    bool estEgale(const Grille &autre) const;
    void definirModeVoisinage(ModeVoisinage mode);
};

#endif