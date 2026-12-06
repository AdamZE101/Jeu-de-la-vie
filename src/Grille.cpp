#include "Grille.hpp"
#include <stdexcept>

Grille::Grille(int nbLignes, int nbColonnes, bool torique)
    : nbLignes(nbLignes), nbColonnes(nbColonnes), torique(torique) {
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw std::invalid_argument("La taille de la grille doit etre positive");
    }
    cellules.resize(static_cast<size_t>(nbLignes) * nbColonnes);
}

int Grille::lignes() const { return nbLignes; }

int Grille::colonnes() const { return nbColonnes; }

bool Grille::estTorique() const { return torique; }

int Grille::index(int l, int c) const { return l * nbColonnes + c; }

void Grille::verifierPosition(int l, int c) const {
    if (l < 0 || l >= nbLignes || c < 0 || c >= nbColonnes) {
        throw std::out_of_range("Position hors de la grille");
    }
}

bool Grille::estVivante(int l, int c) const {
    verifierPosition(l, c);
    return cellules[index(l, c)].estVivante();
}

bool Grille::estObstacle(int l, int c) const {
    verifierPosition(l, c);
    return !cellules[index(l, c)].estModifiable();
}

void Grille::definirCellule(int l, int c, bool vivante) {
    verifierPosition(l, c);
    cellules[index(l, c)] = Cellule(vivante);
}

void Grille::placerObstacle(int l, int c, bool vivante) {
    verifierPosition(l, c);
    cellules[index(l, c)].devenirObstacle(vivante);
}

int Grille::compterVoisinesVivantes(int l, int c) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) {
                continue;
            }
            int ll = l + dl;
            int cc = c + dc;
            if (torique) {
                ll = (ll + nbLignes) % nbLignes;
                cc = (cc + nbColonnes) % nbColonnes;
            } else if (ll < 0 || ll >= nbLignes || cc < 0 || cc >= nbColonnes) {
                continue;
            }
            if (cellules[index(ll, cc)].estVivante()) {
                ++total;
            }
        }
    }
    return total;
}

bool Grille::calculerGenerationSuivante(const Regle& regle) {
    std::vector<char> prochains(cellules.size());
    for (int l = 0; l < nbLignes; ++l) {
        for (int c = 0; c < nbColonnes; ++c) {
            const Cellule& cellule = cellules[index(l, c)];
            prochains[index(l, c)] =
                regle.estVivanteApres(cellule.estVivante(), compterVoisinesVivantes(l, c));
        }
    }

    bool aChange = false;
    for (size_t i = 0; i < cellules.size(); ++i) {
        bool avant = cellules[i].estVivante();
        cellules[i].appliquer(prochains[i] != 0);
        if (cellules[i].estVivante() != avant) {
            aChange = true;
        }
    }
    return aChange;
}

bool Grille::egale(const Grille& autre) const {
    if (nbLignes != autre.nbLignes || nbColonnes != autre.nbColonnes) {
        return false;
    }
    for (size_t i = 0; i < cellules.size(); ++i) {
        if (cellules[i].estVivante() != autre.cellules[i].estVivante()) {
            return false;
        }
    }
    return true;
}