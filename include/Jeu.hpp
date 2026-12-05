#pragma once
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

class Jeu {
public:
    Jeu(Grille grille, std::unique_ptr<Regle> regle);

    bool avancer();
    const Grille& obtenirGrille() const;
    int obtenirIteration() const;

private:
    Grille grille;
    std::unique_ptr<Regle> regle;
    int iteration = 0;
};