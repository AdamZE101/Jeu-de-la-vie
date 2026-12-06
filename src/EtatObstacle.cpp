#include "EtatObstacle.hpp"

EtatObstacle::EtatObstacle(bool vivante) : vivante(vivante) {}

bool EtatObstacle::estVivante() const { return vivante; }

bool EtatObstacle::estModifiable() const { return false; }

std::unique_ptr<EtatCellule> EtatObstacle::transitionVers(bool /*vivante*/) const {
    return std::make_unique<EtatObstacle>(vivante);
}