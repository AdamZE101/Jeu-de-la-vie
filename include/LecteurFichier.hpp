#pragma once
#include <string>
#include "Grille.hpp"

class LecteurFichier {
public:
    static Grille lire(const std::string& chemin, bool torique = false);
};