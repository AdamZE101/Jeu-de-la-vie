#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include "AfficheurGraphique.hpp"
#include "Jeu.hpp"
#include "LecteurFichier.hpp"
#include "ModeConsole.hpp"
#include "RegleConway.hpp"

namespace {
void afficherUsage() {
    std::cout << "Usage :\n"
              << "  jeu <fichier> console [nbIterations] [--torique]\n"
              << "  jeu <fichier> graphique [--torique]\n";
}
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        afficherUsage();
        return 1;
    }

    const std::string chemin = argv[1];
    const std::string mode = argv[2];
    int nbIterations = 10;
    bool torique = false;

    try {
        for (int i = 3; i < argc; ++i) {
            std::string argument = argv[i];
            if (argument == "--torique") {
                torique = true;
            } else {
                nbIterations = std::stoi(argument);
            }
        }

        Jeu jeu(LecteurFichier::lire(chemin, torique), std::make_unique<RegleConway>());

        if (mode == "console") {
            std::filesystem::path entree(chemin);
            std::string dossier =
                (entree.parent_path() / (entree.stem().string() + "_out")).string();
            ModeConsole(jeu).executer(nbIterations, dossier);
        } else if (mode == "graphique") {
            AfficheurGraphique(jeu).executer();
        } else {
            afficherUsage();
            return 1;
        }
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
    return 0;
}