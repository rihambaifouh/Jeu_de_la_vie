#include "composants/Jeu.h"

Jeu::Jeu(Grille grille, std::unique_ptr<RegleEvolution> regle)
    : grille(grille),
      generation(0),
      stable(false),
      regle(std::move(regle))
{
}

void Jeu::initialiser()
{
    generation = 0;
    stable = false;
}

void Jeu::evoluer()
{
    Grille grilleSuivante = grille;

    for (std::size_t i = 0; i < grille.getNombreLignes(); ++i)
    {
        for (std::size_t j = 0; j < grille.getNombreColonnes(); ++j)
        {
            std::size_t voisinesVivantes = grille.compterVoisinesVivantes(i, j);
            const Cellule &cellule = grille.obtenirCellule(i, j);

            std::unique_ptr<EtatCellule> nouvelEtat =
                cellule.calculerEtatSuivant(*regle, voisinesVivantes);

            grilleSuivante.obtenirCellule(i, j).definirEtat(std::move(nouvelEtat));
        }
    }

    stable = grille.estEgale(grilleSuivante);
    grille = grilleSuivante;
    ++generation;
}

void Jeu::ajouterMotif(const Motif &motif, std::size_t ligne, std::size_t colonne)
{
    motif.placer(grille, ligne, colonne);
    stable = false; // la grille a change : la simulation peut reprendre
}

bool Jeu::estStable() const
{
    return stable;
}

std::size_t Jeu::getGeneration() const
{
    return generation;
}

Grille &Jeu::getGrille()
{
    return grille;
}

const Grille &Jeu::getGrille() const
{
    return grille;
}