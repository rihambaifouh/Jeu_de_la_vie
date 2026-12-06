
#ifndef InterfaceSFML_h
#define InterfaceSFML_h

#include <chrono>
#include <cstddef>
#include <SFML/Graphics.hpp>
#include "ihm/Affichage.h"
#include <string>

class InterfaceSFML : public Affichage
{
private:
    sf::RenderWindow fenetre;

    float tailleCellule;
    std::chrono::milliseconds delaiIteration;
    std::size_t nbIterations;

    // Etat de la simulation
    bool enPause;

    // Police pour les textes de l'interface
    sf::Font police;
    bool policeChargee;

    // Gestion du curseur de vitesse
    bool glissementVitesse;

    // Dessin de l'interface
    void dessinerFondBois();
    void dessinerGrille(const Grille &grille);
    void dessinerPanneauCommandes();
    void dessinerTexte(const std::string &texte,
                       unsigned int taille,
                       float x,
                       float y,
                       sf::Color couleur);

    // Actions de l'interface
    void gererClicSouris(Jeu &jeu, int x, int y);
    void ajouterMotifAuCentre(Jeu &jeu, int type);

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
