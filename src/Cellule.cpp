#include "Cellule.hpp"
#include "EtatMort.hpp"
#include "EtatObstacle.hpp"
#include "EtatVivant.hpp"

Cellule::Cellule() : etat(std::make_unique<EtatMort>()) {}

Cellule::Cellule(bool vivante) {
    if (vivante) {
        etat = std::make_unique<EtatVivant>();
    } else {
        etat = std::make_unique<EtatMort>();
    }
}

Cellule::Cellule(const Cellule& autre)
    : etat(autre.etat->transitionVers(autre.etat->estVivante())) {}

Cellule& Cellule::operator=(const Cellule& autre) {
    if (this != &autre) {
        etat = autre.etat->transitionVers(autre.etat->estVivante());
    }
    return *this;
}

bool Cellule::estVivante() const { return etat->estVivante(); }

bool Cellule::estModifiable() const { return etat->estModifiable(); }

void Cellule::appliquer(bool vivante) {
    if (!etat->estModifiable()) {
        return;
    }
    etat = etat->transitionVers(vivante);
}

void Cellule::devenirObstacle(bool vivante) {
    etat = std::make_unique<EtatObstacle>(vivante);
}