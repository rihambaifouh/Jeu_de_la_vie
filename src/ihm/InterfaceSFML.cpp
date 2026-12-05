#include "ihm/InterfaceSFML.h"

#include <SFML/Config.hpp>
#include <iostream>

// Ce fichier fonctionne avec SFML 2 et SFML 3.
// SFML_VERSION_MAJOR vaut 2 ou 3 selon la version installee.
#if SFML_VERSION_MAJOR >= 3
#include <optional>
#endif

InterfaceSFML::InterfaceSFML(std::size_t nbIterations)
    : tailleCellule(20.f),
      delaiIteration(200),
      nbIterations(nbIterations)
{
}

void InterfaceSFML::executer(Jeu &jeu)
{
    const Grille &grille = jeu.getGrille();
    unsigned int largeur = static_cast<unsigned int>(grille.getNombreColonnes() * tailleCellule);
    unsigned int hauteur = static_cast<unsigned int>(grille.getNombreLignes() * tailleCellule);

#if SFML_VERSION_MAJOR >= 3
    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
#else
    fenetre.create(sf::VideoMode(largeur, hauteur), "Jeu de la vie");
#endif

    std::cout << "Touches : G planeur, B bloc, C clignotant, V vaisseau (pose sous la souris)" << std::endl;

    sf::Clock horloge;
    while (fenetre.isOpen())
    {
        gererEvenements(jeu);

        if (horloge.getElapsedTime().asMilliseconds() >= delaiIteration.count())
        {
            mettreAJour(jeu);
            horloge.restart();
        }

        dessiner(jeu.getGrille());
    }
}

void InterfaceSFML::dessiner(const Grille &grille)
{
    fenetre.clear(sf::Color::Black);

    sf::RectangleShape carre(sf::Vector2f(tailleCellule - 1.f, tailleCellule - 1.f));
    carre.setFillColor(sf::Color::White);

    for (std::size_t i = 0; i < grille.getNombreLignes(); ++i)
    {
        for (std::size_t j = 0; j < grille.getNombreColonnes(); ++j)
        {
            if (grille.obtenirCellule(i, j).estVivante())
            {
                carre.setPosition(sf::Vector2f(j * tailleCellule, i * tailleCellule));
                fenetre.draw(carre);
            }
        }
    }

    fenetre.display();
}

void InterfaceSFML::gererEvenements(Jeu &jeu)
{
#if SFML_VERSION_MAJOR >= 3
    // SFML 3 : pollEvent renvoie un std::optional
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent())
    {
        if (evenement->is<sf::Event::Closed>())
        {
            fenetre.close();
        }
        else if (const auto *touche = evenement->getIf<sf::Event::KeyPressed>())
        {
            if (touche->code == sf::Keyboard::Key::Up)
            {
                definirDelaiIteration(delaiIteration - std::chrono::milliseconds(50));
            }
            else if (touche->code == sf::Keyboard::Key::Down)
            {
                definirDelaiIteration(delaiIteration + std::chrono::milliseconds(50));
            }
            else if (touche->code == sf::Keyboard::Key::G)
                poserMotif(jeu, Motif::planeur());
            else if (touche->code == sf::Keyboard::Key::B)
                poserMotif(jeu, Motif::bloc());
            else if (touche->code == sf::Keyboard::Key::C)
                poserMotif(jeu, Motif::clignotant());
            else if (touche->code == sf::Keyboard::Key::V)
                poserMotif(jeu, Motif::vaisseau());
        }
    }
#else
    // SFML 2 : pollEvent remplit un sf::Event
    sf::Event evenement;
    while (fenetre.pollEvent(evenement))
    {
        if (evenement.type == sf::Event::Closed)
        {
            fenetre.close();
        }
        else if (evenement.type == sf::Event::KeyPressed)
        {
            if (evenement.key.code == sf::Keyboard::Up)
            {
                definirDelaiIteration(delaiIteration - std::chrono::milliseconds(50));
            }
            else if (evenement.key.code == sf::Keyboard::Down)
            {
                definirDelaiIteration(delaiIteration + std::chrono::milliseconds(50));
            }
            else if (evenement.key.code == sf::Keyboard::G)
                poserMotif(jeu, Motif::planeur());
            else if (evenement.key.code == sf::Keyboard::B)
                poserMotif(jeu, Motif::bloc());
            else if (evenement.key.code == sf::Keyboard::C)
                poserMotif(jeu, Motif::clignotant());
            else if (evenement.key.code == sf::Keyboard::V)
                poserMotif(jeu, Motif::vaisseau());
        }
    }
#endif
}

// Bonus : pose le motif sur la case sous la souris (au centre si la souris est hors de la fenetre)
void InterfaceSFML::poserMotif(Jeu &jeu, const Motif &motif)
{
    const Grille &grille = jeu.getGrille();
    std::size_t ligne = grille.getNombreLignes() / 2;
    std::size_t colonne = grille.getNombreColonnes() / 2;

    sf::Vector2i souris = sf::Mouse::getPosition(fenetre);
    if (souris.x >= 0 && souris.y >= 0)
    {
        std::size_t l = static_cast<std::size_t>(souris.y / tailleCellule);
        std::size_t c = static_cast<std::size_t>(souris.x / tailleCellule);
        if (l < grille.getNombreLignes() && c < grille.getNombreColonnes())
        {
            ligne = l;
            colonne = c;
        }
    }

    jeu.ajouterMotif(motif, ligne, colonne);
    std::cout << "Motif ajoute : " << motif.getNom() << std::endl;
}

void InterfaceSFML::mettreAJour(Jeu &jeu)
{
    if (!jeu.estStable() && jeu.getGeneration() < nbIterations)
    {
        jeu.evoluer();
    }
}

void InterfaceSFML::definirDelaiIteration(std::chrono::milliseconds delai)
{
    if (delai < std::chrono::milliseconds(10))
    {
        delai = std::chrono::milliseconds(10);
    }
    delaiIteration = delai;
}