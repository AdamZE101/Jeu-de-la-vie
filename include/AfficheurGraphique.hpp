#pragma once
#include <SFML/Graphics.hpp>
#include "Jeu.hpp"

class AfficheurGraphique {
public:
    explicit AfficheurGraphique(Jeu& jeu, int tailleCellule = 10);
    void executer();

private:
    void dessiner();
    void gererEvenements();

    Jeu& jeu;
    int tailleCellule;
    sf::RenderWindow fenetre;
    int delaiMs = 100;
    bool enPause = false;
    bool termine = false;
};