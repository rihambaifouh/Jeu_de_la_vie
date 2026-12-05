#include <iostream>
#include <memory>
#include <cstddef>
#include <string>

#include "composants/Jeu.h"
#include "composants/Grille.h"
#include "composants/Motif.h"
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
        rendreVivante(horizontal, 2, 1);
        rendreVivante(horizontal, 2, 2);
        rendreVivante(horizontal, 2, 3);

        Grille vertical(5, 5, ModeVoisinage::CLASSIQUE);
        rendreVivante(vertical, 1, 2);
        rendreVivante(vertical, 2, 2);
        rendreVivante(vertical, 3, 2);

        toutReussi &= afficherResultat("Clignotant apres 1 iteration",
                                       test.verifierGrille(horizontal, vertical, 1));
        toutReussi &= afficherResultat("Clignotant apres 2 iterations",
                                       test.verifierGrille(horizontal, horizontal, 2));
    }

    // Test 3 : le planeur de l'enonce se decale d'une case en diagonale en 4 iterations
    {
        Grille depart(5, 10, ModeVoisinage::CLASSIQUE);
        rendreVivante(depart, 0, 2);
        rendreVivante(depart, 1, 3);
        rendreVivante(depart, 2, 1);
        rendreVivante(depart, 2, 2);
        rendreVivante(depart, 2, 3);

        Grille attendue(5, 10, ModeVoisinage::CLASSIQUE);
        rendreVivante(attendue, 1, 3);
        rendreVivante(attendue, 2, 4);
        rendreVivante(attendue, 3, 2);
        rendreVivante(attendue, 3, 3);
        rendreVivante(attendue, 3, 4);

        toutReussi &= afficherResultat("Planeur apres 4 iterations",
                                       test.verifierGrille(depart, attendue, 4));
    }

    // Test 4 : en mode torique, le planeur traverse le bord et revient
    {
        Grille depart(5, 5, ModeVoisinage::TORIQUE);
        rendreVivante(depart, 0, 1);
        rendreVivante(depart, 1, 2);
        rendreVivante(depart, 2, 0);
        rendreVivante(depart, 2, 1);
        rendreVivante(depart, 2, 2);

        toutReussi &= afficherResultat("Planeur torique revenu apres 20 iterations",
                                       test.verifierGrille(depart, depart, 20));
    }

    // Test 5 (bonus) : un planeur pose avec Motif bouge comme le planeur de l'enonce
    {
        Grille depart(5, 10, ModeVoisinage::CLASSIQUE);
        Motif::planeur().placer(depart, 0, 1);

        Grille attendue(5, 10, ModeVoisinage::CLASSIQUE);
        rendreVivante(attendue, 1, 3);
        rendreVivante(attendue, 2, 4);
        rendreVivante(attendue, 3, 2);
        rendreVivante(attendue, 3, 3);
        rendreVivante(attendue, 3, 4);

        toutReussi &= afficherResultat("Motif planeur pose puis 4 iterations",
                                       test.verifierGrille(depart, attendue, 4));
    }

    // Test 6 (bonus) : en mode torique, un bloc pose dans le coin revient de l'autre cote
    {
        Grille grille(4, 4, ModeVoisinage::TORIQUE);
        Motif::bloc().placer(grille, 3, 3);

        Grille attendue(4, 4, ModeVoisinage::TORIQUE);
        rendreVivante(attendue, 3, 3);
        rendreVivante(attendue, 3, 0);
        rendreVivante(attendue, 0, 3);
        rendreVivante(attendue, 0, 0);

        toutReussi &= afficherResultat("Motif bloc pose sur le bord d'une grille torique",
                                       test.verifierGrille(grille, attendue, 0));
    }

    std::cout << (toutReussi ? "Tous les tests sont reussis.\n" : "Certains tests ont echoue.\n");
    return toutReussi ? 0 : 1;
}