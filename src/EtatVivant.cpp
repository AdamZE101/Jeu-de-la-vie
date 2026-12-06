#include "EtatVivant.hpp"
#include "EtatMort.hpp"

bool EtatVivant::estVivante() const { return true; }

bool EtatVivant::estModifiable() const { return true; }

std::unique_ptr<EtatCellule> EtatVivant::transitionVers(bool vivante) const {
    if (vivante) {
        return std::make_unique<EtatVivant>();
    }
    return std::make_unique<EtatMort>();
}