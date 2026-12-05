#pragma once
#include "EtatCellule.hpp"

class EtatMort : public EtatCellule {
public:
    bool estVivante() const override;
    bool estModifiable() const override;
    std::unique_ptr<EtatCellule> transitionVers(bool vivante) const override;
};