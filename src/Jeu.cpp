#include "Jeu.hpp"
#include <stdexcept>
#include <utility>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)) {
    if (!this->regle) {
        throw std::invalid_argument("Le jeu a besoin d'une regle");
    }
}

bool Jeu::avancer() {
    bool aChange = grille.calculerGenerationSuivante(*regle);
    ++iteration;
    return aChange;
}

const Grille& Jeu::obtenirGrille() const { return grille; }

int Jeu::obtenirIteration() const { return iteration; }