#include <iostream>
#include <memory>
#include <string>
#include <filesystem>
#include <stdexcept>

#include "composants/Jeu.h"
#include "composants/ModeVoisinage.h"
#include "composants/regles/RegleConway.h"
#include "services/LecteurGrille.h"
#include "ihm/Affichage.h"
#include "ihm/ModeConsole.h"
#include "ihm/InterfaceSFML.h"

void afficherUsage(const std::string& nomProgramme) {
    std::cerr << "Utilisation : " << nomProgramme
              << " <fichier> <console|graphique> <classique|torique> <nbIterations>\n"
              << "Exemple     : " << nomProgramme
              << " exemples/glider.txt console torique 50\n";
}

int main(int argc, char* argv[]) {
    // 1. Lire les arguments
    if (argc != 5) {
        afficherUsage(argv[0]);
        return 1;
    }

    std::string chemin = argv[1];
    std::string mode = argv[2];
    std::string voisinage = argv[3];

    // 2. Verifier les arguments
    if (mode != "console" && mode != "graphique") {
        std::cerr << "Erreur : le mode doit etre 'console' ou 'graphique'.\n";
        return 1;
    }

    if (voisinage != "classique" && voisinage != "torique") {
        std::cerr << "Erreur : le voisinage doit etre 'classique' ou 'torique'.\n";
        return 1;
    }

    // Le nombre d'iterations doit contenir uniquement des chiffres et etre > 0
    std::string texteIterations = argv[4];
    std::size_t nbIterations = 0;
    bool nombreValide = !texteIterations.empty()
        && texteIterations.find_first_not_of("0123456789") == std::string::npos;
    if (nombreValide) {
        try {
            nbIterations = std::stoul(texteIterations);
        } catch (const std::exception&) {
            nombreValide = false;
        }
    }
    if (!nombreValide || nbIterations == 0) {
        std::cerr << "Erreur : le nombre d'iterations doit etre un entier positif.\n";
        return 1;
    }

    ModeVoisinage modeVoisinage = (voisinage == "torique")
                                      ? ModeVoisinage::TORIQUE
                                      : ModeVoisinage::CLASSIQUE;

    try {
        // 3. Charger la grille
        LecteurGrille lecteur;
        Grille grille = lecteur.charger(chemin, modeVoisinage);

        // 4. Creer la regle et le jeu
        Jeu jeu(grille, std::make_unique<RegleConway>());

        // 5. Creer l'affichage choisi
        std::unique_ptr<Affichage> affichage;

        if (mode == "console") {
            std::string dossierSortie =
                std::filesystem::path(chemin).stem().string() + "_out";
            affichage = std::make_unique<ModeConsole>(nbIterations, dossierSortie);
        } else {
            affichage = std::make_unique<InterfaceSFML>(nbIterations);
        }

        // 6. Lancer
        affichage->executer(jeu);

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }

    return 0;
}