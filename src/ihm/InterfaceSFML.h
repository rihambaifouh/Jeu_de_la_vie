#ifndef InterfaceSFML_h
#define InterfaceSFML_h

#include <chrono>
#include <cstddef>
#include <SFML/Graphics.hpp>
#include "ihm/Affichage.h"

class InterfaceSFML : public Affichage
{
private:
    sf::RenderWindow fenetre;
    float tailleCellule;
    std::chrono::milliseconds delaiIteration;
    std::size_t nbIterations;

public:
    InterfaceSFML(std::size_t nbIterations);

    void executer(Jeu &jeu) override;
    void dessiner(const Grille &grille);
    void gererEvenements(Jeu &jeu);
    void poserMotif(Jeu &jeu, const Motif &motif);
    void mettreAJour(Jeu &jeu);
    void definirDelaiIteration(std::chrono::milliseconds delai);
};

#endif