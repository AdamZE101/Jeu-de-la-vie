#pragma once
#include <string>
#include "Jeu.hpp"

class ModeConsole {
public:
    explicit ModeConsole(Jeu& jeu);
    void executer(int nbIterations, const std::string& dossierSortie);

private:
    Jeu& jeu;
};