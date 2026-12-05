#include "AfficheurGraphique.hpp"
#include <algorithm>
#include <optional>

AfficheurGraphique::AfficheurGraphique(Jeu& jeu, int tailleCellule)
    : jeu(jeu),
      tailleCellule(tailleCellule),
      fenetre(sf::VideoMode({static_cast<unsigned>(jeu.obtenirGrille().colonnes() * tailleCellule),
                             static_cast<unsigned>(jeu.obtenirGrille().lignes() * tailleCellule)}),
              "Jeu de la vie") {
    fenetre.setFramerateLimit(60);
}

void AfficheurGraphique::executer() {
    sf::Clock horloge;
    while (fenetre.isOpen()) {
        gererEvenements();

        if (!enPause && !termine && horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
            if (!jeu.avancer()) {
                termine = true;
                fenetre.setTitle("Jeu de la vie - stable");
            }
            horloge.restart();
        }
        dessiner();
    }
}

void AfficheurGraphique::gererEvenements() {
    while (const std::optional evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            switch (touche->code) {
                case sf::Keyboard::Key::Up:     delaiMs = std::max(10, delaiMs - 20); break;
                case sf::Keyboard::Key::Down:   delaiMs = std::min(2000, delaiMs + 20); break;
                case sf::Keyboard::Key::Space:  enPause = !enPause; break;
                case sf::Keyboard::Key::Escape: fenetre.close(); break;
                default: break;
            }
        }
    }
}

void AfficheurGraphique::dessiner() {
    fenetre.clear(sf::Color::White);

    const Grille& grille = jeu.obtenirGrille();
    const float taille = static_cast<float>(tailleCellule - 1);
    sf::RectangleShape carre({taille, taille});

    for (int l = 0; l < grille.lignes(); ++l) {
        for (int c = 0; c < grille.colonnes(); ++c) {
            bool vivante = grille.estVivante(l, c);
            if (grille.estObstacle(l, c)) {
                carre.setFillColor(vivante ? sf::Color(200, 0, 0) : sf::Color(120, 120, 120));
            } else if (vivante) {
                carre.setFillColor(sf::Color::Black);
            } else {
                continue;
            }
            carre.setPosition({static_cast<float>(c * tailleCellule),
                               static_cast<float>(l * tailleCellule)});
            fenetre.draw(carre);
        }
    }
    fenetre.display();
}