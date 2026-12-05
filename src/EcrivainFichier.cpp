#include "EcrivainFichier.hpp"
#include <fstream>
#include <stdexcept>

void EcrivainFichier::ecrire(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + chemin);
    }

    fichier << grille.lignes() << ' ' << grille.colonnes() << '\n';
    for (int l = 0; l < grille.lignes(); ++l) {
        for (int c = 0; c < grille.colonnes(); ++c) {
            if (c > 0) {
                fichier << ' ';
            }
            fichier << (grille.estVivante(l, c) ? 1 : 0);
        }
        fichier << '\n';
    }
}