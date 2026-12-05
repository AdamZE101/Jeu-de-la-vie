#pragma once
#include "EtatCellule.hpp"

class EtatObstacle : public EtatCellule {
public:
    explicit EtatObstacle(bool vivante);

    bool estVivante() const override;
    bool estModifiable() const override;
    std::unique_ptr<EtatCellule> transitionVers(bool vivante) const override;

private:
    bool vivante;
};