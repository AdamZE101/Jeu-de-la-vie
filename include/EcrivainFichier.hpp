#pragma once
#include <string>
#include "Grille.hpp"

class EcrivainFichier {
public:
    static void ecrire(const Grille& grille, const std::string& chemin);
};