#include "LecteurFichier.hpp"
#include <fstream>
#include <stdexcept>

Grille LecteurFichier::lire(const std::string& chemin, bool torique) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    int nbLignes = 0;
    int nbColonnes = 0;
    if (!(fichier >> nbLignes >> nbColonnes) || nbLignes <= 0 || nbColonnes <= 0) {
        throw std::runtime_error("Premiere ligne invalide (attendu : lignes colonnes)");
    }

    Grille grille(nbLignes, nbColonnes, torique);
    for (int l = 0; l < nbLignes; ++l) {
        for (int c = 0; c < nbColonnes; ++c) {
            int valeur = 0;
            if (!(fichier >> valeur)) {
                throw std::runtime_error("Matrice incomplete ou invalide dans " + chemin);
            }
            switch (valeur) {
                case 0: break;
                case 1: grille.definirCellule(l, c, true); break;
                case 2: grille.placerObstacle(l, c, false); break;
                case 3: grille.placerObstacle(l, c, true); break;
                default:
                    throw std::runtime_error("Valeur inconnue dans la matrice : " +
                                             std::to_string(valeur));
            }
        }
    }
    return grille;
}