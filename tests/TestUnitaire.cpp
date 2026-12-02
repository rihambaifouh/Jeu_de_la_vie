#include <iostream>
#include <memory>
#include <cstddef>
#include <string>

#include "composants/Jeu.h"
#include "composants/Grille.h"
#include "composants/etats/Vivante.h"
#include "composants/regles/RegleConway.h"

class TestUnitaire
{
public:
    bool verifierGrille(const Grille &initiale, const Grille &attendue,
                        std::size_t nbIterations) const
    {
        Jeu jeu(initiale, std::make_unique<RegleConway>());
        for (std::size_t i = 0; i < nbIterations; ++i)
        {
            jeu.evoluer();
        }
        return jeu.getGrille().estEgale(attendue);
    }
};

void rendreVivante(Grille &grille, std::size_t ligne, std::size_t colonne)
{
    grille.obtenirCellule(ligne, colonne).definirEtat(std::make_unique<Vivante>());
}

bool afficherResultat(const std::string &nom, bool reussi)
{
    std::cout << (reussi ? "[OK]    " : "[ECHEC] ") << nom << "\n";
    return reussi;
}

int main()
{
    TestUnitaire test;
    bool toutReussi = true;

    // Test 1 : un bloc 2x2 ne change pas
    {
        Grille bloc(4, 4, ModeVoisinage::CLASSIQUE);
        rendreVivante(bloc, 1, 1);
        rendreVivante(bloc, 1, 2);
        rendreVivante(bloc, 2, 1);
        rendreVivante(bloc, 2, 2);
        toutReussi &= afficherResultat("Bloc stable apres 5 iterations",
                                       test.verifierGrille(bloc, bloc, 5));
    }

    // Test 2 : le clignotant revient a sa forme apres 2 iterations
    {
        Grille horizontal(5, 5, ModeVoisinage::CLASSIQUE);