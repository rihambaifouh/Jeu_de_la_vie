#ifndef Affichage_h
#define Affichage_h

#include "composants/Jeu.h"

class Affichage {
public:
    virtual ~Affichage() = default;

    virtual void executer(Jeu& jeu) = 0;
};

#endif