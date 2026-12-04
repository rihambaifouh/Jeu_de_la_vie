#include "ihm/ModeConsole.h"
#include "services/EcrivainGrille.h"

#include <filesystem>
#include <iostream>

ModeConsole::ModeConsole(std::size_t nbIterations, const std::string& dossierSortie)
    : nbIterations(nbIterations),
      dossierSortie(dossierSortie) {
}

void ModeConsole::executer(Jeu& jeu) {
    EcrivainGrille ecrivain;

    // On vide le dossier pour ne pas garder les fichiers d'une ancienne execution
    std::filesystem::remove_all(dossierSortie);
    std::filesystem::create_directories(dossierSortie);
    ecrivain.enregistrer(jeu.getGrille(), dossierSortie + "/iteration_0.txt");

    while (jeu.getGeneration() < nbIterations && !jeu.estStable()) {
        jeu.evoluer();
        ecrivain.enregistrer(jeu.getGrille(),
                             dossierSortie + "/iteration_" + std::to_string(jeu.getGeneration()) + ".txt");
    }

    std::cout << jeu.getGeneration() << " iteration(s) enregistree(s) dans "
              << dossierSortie << "\n";
    if (jeu.estStable()) {
        std::cout << "La grille est stable.\n";
    }
}