#pragma once
#include <vector>
#include "Cellule.hpp"
#include "Regle.hpp"

class Grille {
public:
    Grille(int nbLignes, int nbColonnes, bool torique = false);

    int lignes() const;
    int colonnes() const;
    bool estTorique() const;

    bool estVivante(int l, int c) const;
    bool estObstacle(int l, int c) const;
    void definirCellule(int l, int c, bool vivante);
    void placerObstacle(int l, int c, bool vivante);

    int compterVoisinesVivantes(int l, int c) const;
    bool calculerGenerationSuivante(const Regle& regle);
    bool egale(const Grille& autre) const;

private:
    int index(int l, int c) const;
    void verifierPosition(int l, int c) const;

    int nbLignes;
    int nbColonnes;
    bool torique;
    std::vector<Cellule> cellules;
};