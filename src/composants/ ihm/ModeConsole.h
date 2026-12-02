#ifndef ModeConsole_h
#define ModeConsole_h

#include <cstddef>
#include <string>
#include "ihm/Affichage.h"

class ModeConsole : public Affichage {
private:
    std::size_t nbIterations;
    std::string dossierSortie;

public:
    ModeConsole(std::size_t nbIterations, const std::string& dossierSortie);

    void executer(Jeu& jeu) override;
};

#endif