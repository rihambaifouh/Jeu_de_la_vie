#ifndef Motif_h
#define Motif_h

#include <string>
#include <vector>
#include <cstddef>
#include "composants/Grille.h"

// Bonus : construction pre-programmee (planeur, bloc, ...) que l'on pose sur la grille.
class Motif
{
private:
    std::string nom;
    // positions des cellules vivantes, relatives au coin haut-gauche du motif
    std::vector<std::pair<int, int>> cellulesVivantes;

public:
    Motif(std::string nom, std::vector<std::pair<int, int>> cellulesVivantes);

    // Pose le motif a partir de (ligne, colonne).
    // Grille torique : le motif revient de l'autre cote. Grille classique : ce qui depasse est ignore.
    void placer(Grille &grille, std::size_t ligne, std::size_t colonne) const;

    const std::string &getNom() const;

    static Motif planeur();
    static Motif bloc();
    static Motif clignotant();
    static Motif vaisseau();
};

#endif