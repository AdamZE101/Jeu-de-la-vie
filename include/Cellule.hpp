#pragma once
#include <memory>
#include "EtatCellule.hpp"

class Cellule {
public:
    Cellule();
    explicit Cellule(bool vivante);

    Cellule(const Cellule& autre);
    Cellule& operator=(const Cellule& autre);
    Cellule(Cellule&&) noexcept = default;
    Cellule& operator=(Cellule&&) noexcept = default;

    bool estVivante() const;
    bool estModifiable() const;
    void appliquer(bool vivante);
    void devenirObstacle(bool vivante);

private:
    std::unique_ptr<EtatCellule> etat;
};