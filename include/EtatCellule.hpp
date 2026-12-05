#pragma once
#include <memory>

class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    virtual bool estVivante() const = 0;
    virtual bool estModifiable() const = 0;
    virtual std::unique_ptr<EtatCellule> transitionVers(bool vivante) const = 0;
}; 