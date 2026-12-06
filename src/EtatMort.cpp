#include "EtatMort.hpp"
#include "EtatVivant.hpp"

bool EtatMort::estVivante() const { return false; }

bool EtatMort::estModifiable() const { return true; }

std::unique_ptr<EtatCellule> EtatMort::transitionVers(bool vivante) const {
    if (vivante) {
        return std::make_unique<EtatVivant>();
    }
    return std::make_unique<EtatMort>();
}