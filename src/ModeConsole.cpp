#include "ModeConsole.hpp"
#include <filesystem>
#include <iostream>
#include "EcrivainFichier.hpp"

ModeConsole::ModeConsole(Jeu& jeu) : jeu(jeu) {}

void ModeConsole::executer(int nbIterations, const std::string& dossierSortie) {
    std::filesystem::create_directories(dossierSortie);

    for (int i = 0; i < nbIterations; ++i) {
        bool aChange = jeu.avancer();
        std::string chemin =
            dossierSortie + "/iteration_" + std::to_string(jeu.obtenirIteration()) + ".txt";
        EcrivainFichier::ecrire(jeu.obtenirGrille(), chemin);

        if (!aChange) {
            std::cout << "Automate stable a l'iteration " << jeu.obtenirIteration() << ".\n";
            break;
        }
    }
    std::cout << jeu.obtenirIteration() << " iteration(s) ecrite(s) dans " << dossierSortie
              << '\n';
}