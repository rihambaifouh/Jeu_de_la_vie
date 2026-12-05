#ifndef Jeu_h
#define Jeu_h

#include <memory>
#include <cstddef>
#include "composants/Grille.h"
#include "composants/regles/RegleEvolution.h"
#include "composants/Motif.h"

class Jeu
{
private:
    Grille grille;
    std::size_t generation;
    bool stable;
    std::unique_ptr<RegleEvolution> regle;

public:
    Jeu(Grille grille, std::unique_ptr<RegleEvolution> regle);

    void initialiser();
    void evoluer();
    void ajouterMotif(const Motif &motif, std::size_t ligne, std::size_t colonne);

    bool estStable() const;
    std::size_t getGeneration() const;

    Grille &getGrille();
    const Grille &getGrille() const;
};

#endif