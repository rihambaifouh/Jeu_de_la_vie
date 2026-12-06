#include "ihm/InterfaceSFML.h"

#include <SFML/Config.hpp>
#include <iostream>
#include <algorithm>
#include <string>

#if SFML_VERSION_MAJOR >= 3
#include <optional>
#endif

namespace
{
    constexpr unsigned int LARGEUR = 1440;
    constexpr unsigned int HAUTEUR = 900;

    // Couleurs bois et briques
    const sf::Color BOIS_FOND(56, 28, 16);
    const sf::Color BOIS_MOYEN(92, 48, 24);
    const sf::Color BOIS_BORD(85, 42, 20);
    const sf::Color BOIS_CLAIR(135, 78, 38);
    const sf::Color BOIS_LUMIERE(180, 112, 56);

    const sf::Color BRIQUE_MORTE(68, 37, 29);
    const sf::Color BRIQUE_BORD(40, 22, 18);
    const sf::Color BRIQUE_VIVANTE(255, 182, 72);
    const sf::Color BRIQUE_HALO(170, 88, 30);
    const sf::Color OR(255, 216, 145);

    const sf::Color VERT(59, 125, 53);
    const sf::Color VERT_CLAIR(89, 160, 78);

    constexpr float ZONE_JEU_X = 35.f;
    constexpr float ZONE_JEU_Y = 105.f;
    constexpr float ZONE_JEU_W = 1370.f;
    constexpr float ZONE_JEU_H = 560.f;

    constexpr float PANEL_X = 35.f;
    constexpr float PANEL_Y = 700.f;
    constexpr float PANEL_W = 1370.f;
    constexpr float PANEL_H = 170.f;

    float calculerTailleCellule(const Grille& grille)
    {
        if (grille.getNombreLignes() == 0 ||
            grille.getNombreColonnes() == 0)
            return 20.f;

        const float largeur =
            ZONE_JEU_W / static_cast<float>(grille.getNombreColonnes());
        const float hauteur =
            ZONE_JEU_H / static_cast<float>(grille.getNombreLignes());

        return std::min(largeur, hauteur);
    }

    float calculerDebutX(const Grille& grille, float taille)
    {
        const float largeur = grille.getNombreColonnes() * taille;
        return ZONE_JEU_X + (ZONE_JEU_W - largeur) / 2.f;
    }

    float calculerDebutY(const Grille& grille, float taille)
    {
        const float hauteur = grille.getNombreLignes() * taille;
        return ZONE_JEU_Y + (ZONE_JEU_H - hauteur) / 2.f;
    }
}

// --------------------------------------------------
// CONSTRUCTEUR
// --------------------------------------------------

InterfaceSFML::InterfaceSFML(std::size_t nbIterations)
    : tailleCellule(20.f),
      delaiIteration(200),
      nbIterations(nbIterations),
      enPause(false),
      policeChargee(false),
      glissementVitesse(false)
{
}

// --------------------------------------------------
// EXECUTION
// --------------------------------------------------

void InterfaceSFML::executer(Jeu& jeu)
{
#if SFML_VERSION_MAJOR >= 3
    fenetre.create(sf::VideoMode({LARGEUR, HAUTEUR}), "Jeu de la Vie - Conway");
#else
    fenetre.create(sf::VideoMode(LARGEUR, HAUTEUR), "Jeu de la Vie - Conway");
#endif

    fenetre.setFramerateLimit(60);

#if SFML_VERSION_MAJOR >= 3
    policeChargee = police.openFromFile(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    if (!policeChargee)
        policeChargee = police.openFromFile(
            "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf");
#else
    policeChargee = police.loadFromFile(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    if (!policeChargee)
        policeChargee = police.loadFromFile(
            "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf");
#endif

    if (!policeChargee)
        std::cout << "Police non trouvee." << std::endl;

    std::cout << "\n===== JEU DE LA VIE =====\n"
              << "P : Pause / Reprendre\n"
              << "G : Planeur\n"
              << "B : Bloc\n"
              << "C : Clignotant\n"
              << "V : Vaisseau\n"
              << "Fleche haut : Accelerer\n"
              << "Fleche bas : Ralentir\n"
              << "=========================\n";

    sf::Clock horloge;

    while (fenetre.isOpen())
    {
        gererEvenements(jeu);

        if (!enPause &&
            horloge.getElapsedTime().asMilliseconds() >= delaiIteration.count())
        {
            mettreAJour(jeu);
            horloge.restart();
        }

        dessiner(jeu.getGrille());
    }
}

// --------------------------------------------------
// TEXTE
// --------------------------------------------------

void InterfaceSFML::dessinerTexte(
    const std::string& texte,
    unsigned int taille,
    float x,
    float y,
    sf::Color couleur)
{
    if (!policeChargee)
        return;

#if SFML_VERSION_MAJOR >= 3
    sf::Text affichage(police, texte, taille);
#else
    sf::Text affichage(texte, police, taille);
#endif

    affichage.setFillColor(couleur);
    affichage.setStyle(sf::Text::Bold);
    affichage.setPosition(sf::Vector2f(x, y));
    fenetre.draw(affichage);
}

// --------------------------------------------------
// FOND UNIFORME MARRON
// --------------------------------------------------

void InterfaceSFML::dessinerFondBois()
{
    fenetre.clear(sf::Color(56, 28, 16));
}

// --------------------------------------------------
// GRILLE EN BRIQUES
// --------------------------------------------------

void InterfaceSFML::dessinerGrille(const Grille& grille)
{
    tailleCellule = calculerTailleCellule(grille);

    const float debutX = calculerDebutX(grille, tailleCellule);
    const float debutY = calculerDebutY(grille, tailleCellule);
    const float largeur = grille.getNombreColonnes() * tailleCellule;
    const float hauteur = grille.getNombreLignes() * tailleCellule;

    // Cadre interieur conserve
    sf::RectangleShape cadre(sf::Vector2f(largeur + 18.f, hauteur + 18.f));
    cadre.setPosition(sf::Vector2f(debutX - 9.f, debutY - 9.f));
    cadre.setFillColor(BOIS_BORD);
    cadre.setOutlineThickness(5.f);
    cadre.setOutlineColor(BOIS_LUMIERE);
    fenetre.draw(cadre);

    // Cellules
    for (std::size_t i = 0; i < grille.getNombreLignes(); ++i)
    {
        for (std::size_t j = 0; j < grille.getNombreColonnes(); ++j)
        {
            const float x = debutX + j * tailleCellule;
            const float y = debutY + i * tailleCellule;
            const bool vivante = grille.obtenirCellule(i, j).estVivante();

            sf::RectangleShape brique(
                sf::Vector2f(tailleCellule - 1.f, tailleCellule - 1.f));
            brique.setPosition(sf::Vector2f(x + 0.5f, y + 0.5f));

            if (vivante)
            {
                sf::RectangleShape halo(
                    sf::Vector2f(tailleCellule - 0.5f, tailleCellule - 0.5f));
                halo.setPosition(sf::Vector2f(x + 0.25f, y + 0.25f));
                halo.setFillColor(BRIQUE_HALO);
                fenetre.draw(halo);

                brique.setFillColor(BRIQUE_VIVANTE);
                brique.setOutlineThickness(1.f);
                brique.setOutlineColor(OR);
            }
            else
            {
                brique.setFillColor(BRIQUE_MORTE);
                brique.setOutlineThickness(1.f);
                brique.setOutlineColor(BRIQUE_BORD);
            }

            fenetre.draw(brique);

            // Relief des briques
            if (tailleCellule >= 10.f)
            {
                sf::RectangleShape relief(
                    sf::Vector2f(tailleCellule - 4.f, 1.5f));
                relief.setPosition(sf::Vector2f(x + 2.f, y + 2.f));
                relief.setFillColor(vivante ? OR : sf::Color(96, 56, 42));
                fenetre.draw(relief);
            }
        }
    }
}

// --------------------------------------------------
// PANNEAU COMMANDES
// --------------------------------------------------

void InterfaceSFML::dessinerPanneauCommandes()
{
    // 1. PANNEAU PRINCIPAL DES COMMANDES
    sf::RectangleShape panneau(sf::Vector2f(PANEL_W, PANEL_H));
    panneau.setPosition(sf::Vector2f(PANEL_X, PANEL_Y));
    panneau.setFillColor(BOIS_BORD);
    panneau.setOutlineThickness(5.f);
    panneau.setOutlineColor(BOIS_LUMIERE);
    fenetre.draw(panneau);

    // 2. FONCTION DE CENTRAGE DES TEXTES
    auto texteCentre = [&](const std::string& contenu,
                           unsigned int taille,
                           float centreX,
                           float centreY,
                           sf::Color couleur)
    {
        if (!policeChargee)
            return;

#if SFML_VERSION_MAJOR >= 3
        sf::Text texte(police, contenu, taille);
        const sf::FloatRect limites = texte.getLocalBounds();
        texte.setOrigin(sf::Vector2f(
            limites.position.x + limites.size.x / 2.f,
            limites.position.y + limites.size.y / 2.f));
#else
        sf::Text texte(contenu, police, taille);
        const sf::FloatRect limites = texte.getLocalBounds();
        texte.setOrigin(
            limites.left + limites.width / 2.f,
            limites.top + limites.height / 2.f);
#endif

        texte.setFillColor(couleur);
        texte.setStyle(sf::Text::Bold);
        texte.setPosition(sf::Vector2f(centreX, centreY));
        fenetre.draw(texte);
    };

    // 3. BOUTON PAUSE ET REPRENDRE
    sf::RectangleShape boutonPause(sf::Vector2f(330.f, 92.f));
    boutonPause.setPosition(sf::Vector2f(65.f, 748.f));
    boutonPause.setFillColor(enPause ? VERT_CLAIR : VERT);
    boutonPause.setOutlineThickness(4.f);
    boutonPause.setOutlineColor(OR);
    fenetre.draw(boutonPause);

    if (enPause)
    {
        // Icône lecture
        sf::ConvexShape lecture;
        lecture.setPointCount(3);
        lecture.setPoint(0, sf::Vector2f(0.f, 0.f));
        lecture.setPoint(1, sf::Vector2f(0.f, 34.f));
        lecture.setPoint(2, sf::Vector2f(28.f, 17.f));
        lecture.setPosition(sf::Vector2f(95.f, 777.f));
        lecture.setFillColor(sf::Color::White);
        fenetre.draw(lecture);

        texteCentre("REPRENDRE", 24, 245.f, 794.f, sf::Color::White);
    }
    else
    {
        // Icône pause
        sf::RectangleShape barre1(sf::Vector2f(9.f, 34.f));
        barre1.setPosition(sf::Vector2f(95.f, 777.f));
        barre1.setFillColor(sf::Color::White);
        fenetre.draw(barre1);

        sf::RectangleShape barre2(sf::Vector2f(9.f, 34.f));
        barre2.setPosition(sf::Vector2f(112.f, 777.f));
        barre2.setFillColor(sf::Color::White);
        fenetre.draw(barre2);

        texteCentre("PAUSE", 24, 245.f, 794.f, sf::Color::White);
    }

    // 4. TITRE ET BARRE DE REGLAGE DE LA VITESSE
    texteCentre("VITESSE", 21, 615.f, 742.f, OR);

    sf::RectangleShape fondSlider(sf::Vector2f(300.f, 12.f));
    fondSlider.setPosition(sf::Vector2f(465.f, 795.f));
    fondSlider.setFillColor(BOIS_FOND);
    fondSlider.setOutlineThickness(2.f);
    fondSlider.setOutlineColor(OR);
    fenetre.draw(fondSlider);

    float progression =
        1.f - (static_cast<float>(delaiIteration.count()) - 10.f) / 590.f;
    progression = std::clamp(progression, 0.f, 1.f);

    sf::CircleShape curseur(13.f);
    curseur.setPosition(sf::Vector2f(465.f + progression * 274.f, 788.f));
    curseur.setFillColor(OR);
    curseur.setOutlineThickness(2.f);
    curseur.setOutlineColor(BOIS_CLAIR);
    fenetre.draw(curseur);

    // Etiquettes de vitesse
    texteCentre("LENTE", 13, 490.f, 835.f, OR);
    texteCentre("RAPIDE", 13, 710.f, 835.f, OR);

    // 5. SEPARATEUR ENTRE VITESSE ET MOTIFS
    sf::RectangleShape separateur(sf::Vector2f(3.f, 118.f));
    separateur.setPosition(sf::Vector2f(835.f, 728.f));
    separateur.setFillColor(BOIS_LUMIERE);
    fenetre.draw(separateur);

    // 6. TITRE ET BOUTONS DES MOTIFS
    texteCentre("MOTIFS", 21, 1100.f, 738.f, OR);

    const float positions[] = {870.f, 995.f, 1120.f, 1245.f};
    const char* noms[] = {
        "Planeur (G)", "Bloc (B)", "Clignotant (C)", "Vaisseau (V)"
    };

    for (int i = 0; i < 4; ++i)
    {
        sf::RectangleShape bouton(sf::Vector2f(110.f, 95.f));
        bouton.setPosition(sf::Vector2f(positions[i], 755.f));
        bouton.setFillColor(BOIS_CLAIR);
        bouton.setOutlineThickness(3.f);
        bouton.setOutlineColor(OR);
        fenetre.draw(bouton);

        texteCentre(std::to_string(i + 1), 19,
                    positions[i] + 55.f, 779.f, OR);
        texteCentre(noms[i], 11,
                    positions[i] + 55.f, 825.f, sf::Color::White);
    }
}

// --------------------------------------------------
// DESSIN COMPLET
// --------------------------------------------------

void InterfaceSFML::dessiner(const Grille& grille)
{
    dessinerFondBois();

    // Titre
    sf::RectangleShape titre(sf::Vector2f(560.f, 84.f));
    titre.setPosition(sf::Vector2f(440.f, 26.f));
    titre.setFillColor(BOIS_CLAIR);
    titre.setOutlineThickness(5.f);
    titre.setOutlineColor(BOIS_LUMIERE);
    fenetre.draw(titre);

    dessinerTexte("JEU DE LA VIE", 38, 545.f, 40.f, OR);
    dessinerGrille(grille);
    dessinerPanneauCommandes();

    fenetre.display();
}

// --------------------------------------------------
// AJOUTER UN MOTIF AU CENTRE
// --------------------------------------------------

void InterfaceSFML::ajouterMotifAuCentre(Jeu& jeu, int type)
{
    const Grille& grille = jeu.getGrille();
    const std::size_t ligne = grille.getNombreLignes() / 2;
    const std::size_t colonne = grille.getNombreColonnes() / 2;

    switch (type)
    {
        case 0: jeu.ajouterMotif(Motif::planeur(), ligne, colonne); break;
        case 1: jeu.ajouterMotif(Motif::bloc(), ligne, colonne); break;
        case 2: jeu.ajouterMotif(Motif::clignotant(), ligne, colonne); break;
        case 3: jeu.ajouterMotif(Motif::vaisseau(), ligne, colonne); break;
    }
}

// --------------------------------------------------
// GESTION DES CLICS
// --------------------------------------------------

void InterfaceSFML::gererClicSouris(Jeu& jeu, int x, int y)
{
    // Pause / Reprendre
    if (x >= 65 && x <= 395 && y >= 748 && y <= 840)
    {
        enPause = !enPause;
        std::cout << (enPause ? "Pause" : "Reprise") << std::endl;
        return;
    }

    // Slider de vitesse
    if (x >= 465 && x <= 765 && y >= 780 && y <= 815)
    {
        float progression = (x - 465.f) / 300.f;
        progression = std::clamp(progression, 0.f, 1.f);

        const int delai = static_cast<int>(600.f - progression * 590.f);
        definirDelaiIteration(std::chrono::milliseconds(delai));
        glissementVitesse = true;
        return;
    }

    // Boutons des motifs
    if (y >= 755 && y <= 850)
    {
        if (x >= 870 && x <= 980) ajouterMotifAuCentre(jeu, 0);
        else if (x >= 995 && x <= 1105) ajouterMotifAuCentre(jeu, 1);
        else if (x >= 1120 && x <= 1230) ajouterMotifAuCentre(jeu, 2);
        else if (x >= 1245 && x <= 1355) ajouterMotifAuCentre(jeu, 3);
    }
}

// --------------------------------------------------
// EVENEMENTS SFML 2 ET SFML 3
// --------------------------------------------------

void InterfaceSFML::gererEvenements(Jeu& jeu)
{
#if SFML_VERSION_MAJOR >= 3

    while (const std::optional<sf::Event> evenement = fenetre.pollEvent())
    {
        if (evenement->is<sf::Event::Closed>())
        {
            fenetre.close();
        }
        else if (const auto* clic =
                     evenement->getIf<sf::Event::MouseButtonPressed>())
        {
            if (clic->button == sf::Mouse::Button::Left)
                gererClicSouris(jeu, clic->position.x, clic->position.y);
        }
        else if (evenement->is<sf::Event::MouseButtonReleased>())
        {
            glissementVitesse = false;
        }
        else if (const auto* mouvement =
                     evenement->getIf<sf::Event::MouseMoved>())
        {
            if (glissementVitesse)
                gererClicSouris(jeu, mouvement->position.x, mouvement->position.y);
        }
        else if (const auto* touche =
                     evenement->getIf<sf::Event::KeyPressed>())
        {
            if (touche->code == sf::Keyboard::Key::P)
                enPause = !enPause;
            else if (touche->code == sf::Keyboard::Key::Up)
                definirDelaiIteration(delaiIteration - std::chrono::milliseconds(50));
            else if (touche->code == sf::Keyboard::Key::Down)
                definirDelaiIteration(delaiIteration + std::chrono::milliseconds(50));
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

    sf::Event evenement;
    while (fenetre.pollEvent(evenement))
    {
        if (evenement.type == sf::Event::Closed)
        {
            fenetre.close();
        }
        else if (evenement.type == sf::Event::MouseButtonPressed)
        {
            if (evenement.mouseButton.button == sf::Mouse::Left)
                gererClicSouris(jeu,
                                evenement.mouseButton.x,
                                evenement.mouseButton.y);
        }
        else if (evenement.type == sf::Event::MouseButtonReleased)
        {
            glissementVitesse = false;
        }
        else if (evenement.type == sf::Event::MouseMoved)
        {
            if (glissementVitesse)
                gererClicSouris(jeu,
                                evenement.mouseMove.x,
                                evenement.mouseMove.y);
        }
        else if (evenement.type == sf::Event::KeyPressed)
        {
            if (evenement.key.code == sf::Keyboard::P)
                enPause = !enPause;
            else if (evenement.key.code == sf::Keyboard::Up)
                definirDelaiIteration(delaiIteration - std::chrono::milliseconds(50));
            else if (evenement.key.code == sf::Keyboard::Down)
                definirDelaiIteration(delaiIteration + std::chrono::milliseconds(50));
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

// --------------------------------------------------
// PLACEMENT DU MOTIF SOUS LA SOURIS
// --------------------------------------------------

void InterfaceSFML::poserMotif(Jeu& jeu, const Motif& motif)
{
    const Grille& grille = jeu.getGrille();

    tailleCellule = calculerTailleCellule(grille);
    const float debutX = calculerDebutX(grille, tailleCellule);
    const float debutY = calculerDebutY(grille, tailleCellule);

    std::size_t ligne = grille.getNombreLignes() / 2;
    std::size_t colonne = grille.getNombreColonnes() / 2;

    const sf::Vector2i souris = sf::Mouse::getPosition(fenetre);

    if (souris.x >= debutX && souris.y >= debutY)
    {
        const std::size_t l = static_cast<std::size_t>(
            (souris.y - debutY) / tailleCellule);
        const std::size_t c = static_cast<std::size_t>(
            (souris.x - debutX) / tailleCellule);

        if (l < grille.getNombreLignes() &&
            c < grille.getNombreColonnes())
        {
            ligne = l;
            colonne = c;
        }
    }

    jeu.ajouterMotif(motif, ligne, colonne);
    std::cout << "Motif ajoute : " << motif.getNom() << std::endl;
}

// --------------------------------------------------
// MISE A JOUR
// --------------------------------------------------

void InterfaceSFML::mettreAJour(Jeu& jeu)
{
    if (!jeu.estStable() && jeu.getGeneration() < nbIterations)
        jeu.evoluer();
}

// --------------------------------------------------
// REGLAGE DE LA VITESSE
// --------------------------------------------------

void InterfaceSFML::definirDelaiIteration(std::chrono::milliseconds delai)
{
    if (delai < std::chrono::milliseconds(10))
        delai = std::chrono::milliseconds(10);

    if (delai > std::chrono::milliseconds(600))
        delai = std::chrono::milliseconds(600);

    delaiIteration = delai;
}
