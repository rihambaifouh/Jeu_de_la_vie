#include "ihm/InterfaceSFML.h"

#include <optional>

InterfaceSFML::InterfaceSFML(std::size_t nbIterations)
    : tailleCellule(20.f),
      delaiIteration(200),
      nbIterations(nbIterations) {
}

void InterfaceSFML::executer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    unsigned int largeur = static_cast<unsigned int>(grille.getNombreColonnes() * tailleCellule);
    unsigned int hauteur = static_cast<unsigned int>(grille.getNombreLignes() * tailleCellule);

    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");

    sf::Clock horloge;
    while (fenetre.isOpen()) {
        gererEvenements();

        if (horloge.getElapsedTime().asMilliseconds() >= delaiIteration.count()) {
            mettreAJour(jeu);
            horloge.restart();
        }

        dessiner(jeu.getGrille());
    }
}

void InterfaceSFML::dessiner(const Grille& grille) {
    fenetre.clear(sf::Color::Black);

    sf::RectangleShape carre({tailleCellule - 1.f, tailleCellule - 1.f});
    carre.setFillColor(sf::Color::White);

    for (std::size_t i = 0; i < grille.getNombreLignes(); ++i) {
        for (std::size_t j = 0; j < grille.getNombreColonnes(); ++j) {
            if (grille.obtenirCellule(i, j).estVivante()) {
                carre.setPosition({j * tailleCellule, i * tailleCellule});
                fenetre.draw(carre);
            }
        }
    }

    fenetre.display();
}

void InterfaceSFML::gererEvenements() {
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            if (touche->code == sf::Keyboard::Key::Up) {
                definirDelaiIteration(delaiIteration - std::chrono::milliseconds(50));
            } else if (touche->code == sf::Keyboard::Key::Down) {
                definirDelaiIteration(delaiIteration + std::chrono::milliseconds(50));
            }
        }
    }
}

void InterfaceSFML::mettreAJour(Jeu& jeu) {
    if (!jeu.estStable() && jeu.getGeneration() < nbIterations) {
        jeu.evoluer();
    }
}

void InterfaceSFML::definirDelaiIteration(std::chrono::milliseconds delai) {
    if (delai < std::chrono::milliseconds(10)) {
        delai = std::chrono::milliseconds(10);
    }
    delaiIteration = delai;
}
