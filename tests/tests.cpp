#include <cstdio>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "EcrivainFichier.hpp"
#include "Jeu.hpp"
#include "LecteurFichier.hpp"
#include "RegleConway.hpp"

namespace {

int reussis = 0;
int echoues = 0;

void verifier(bool condition, const std::string& nom) {
    if (condition) {
        ++reussis;
        std::cout << "[OK]    " << nom << '\n';
    } else {
        ++echoues;
        std::cout << "[ECHEC] " << nom << '\n';
    }
}

Grille depuisMotif(const std::vector<std::string>& motif, bool torique = false) {
    Grille grille(static_cast<int>(motif.size()), static_cast<int>(motif[0].size()), torique);
    for (int l = 0; l < grille.lignes(); ++l) {
        for (int c = 0; c < grille.colonnes(); ++c) {
            char car = motif[l][c];
            if (car == '#') grille.definirCellule(l, c, true);
            if (car == 'X') grille.placerObstacle(l, c, true);
            if (car == 'o') grille.placerObstacle(l, c, false);
        }
    }
    return grille;
}

}

bool testerGrille(const Grille& initiale, const Grille& attendue, int nbIterations) {
    Jeu jeu(initiale, std::make_unique<RegleConway>());
    for (int i = 0; i < nbIterations; ++i) {
        jeu.avancer();
    }
    return jeu.obtenirGrille().egale(attendue);
}

int main() {
    RegleConway regle;
    verifier(regle.estVivanteApres(false, 3), "Regle : morte + 3 voisines -> nait");
    verifier(regle.estVivanteApres(true, 2), "Regle : vivante + 2 voisines -> survit");
    verifier(!regle.estVivanteApres(true, 1), "Regle : vivante + 1 voisine -> meurt");
    verifier(!regle.estVivanteApres(true, 4), "Regle : vivante + 4 voisines -> meurt");

    Grille horizontal = depuisMotif({".....", ".....", ".###.", ".....", "....."});
    Grille vertical   = depuisMotif({".....", "..#..", "..#..", "..#..", "....."});
    verifier(testerGrille(horizontal, vertical, 1), "Clignotant apres 1 iteration");
    verifier(testerGrille(horizontal, horizontal, 2), "Clignotant apres 2 iterations");

    Grille bloc = depuisMotif({"....", ".##.", ".##.", "...."});
    verifier(testerGrille(bloc, bloc, 5), "Bloc stable apres 5 iterations");

    Grille planeur = depuisMotif({".#....", "..#...", "###...", "......", "......", "......"});
    Grille planeurDecale = depuisMotif({"......", "..#...", "...#..", ".###..", "......", "......"});
    verifier(testerGrille(planeur, planeurDecale, 4), "Planeur apres 4 iterations");

    Grille planeurTore = depuisMotif({".#...", "..#..", "###..", ".....", "....."}, true);
    verifier(testerGrille(planeurTore, planeurTore, 20), "Planeur torique apres 20 iterations");

    Grille obstacles = depuisMotif({".....", ".X...", ".....", "..##.", "..#o."});
    Jeu jeuObstacles(obstacles, std::make_unique<RegleConway>());
    jeuObstacles.avancer();
    verifier(jeuObstacles.obtenirGrille().estVivante(1, 1), "Obstacle vivant isole reste vivant");
    verifier(!jeuObstacles.obtenirGrille().estVivante(4, 3), "Obstacle mort avec 3 voisines reste mort");

    Jeu jeuBloc(bloc, std::make_unique<RegleConway>());
    verifier(!jeuBloc.avancer(), "avancer() renvoie false quand l'automate n'evolue plus");

    const std::string fichier = "test_tmp.txt";
    EcrivainFichier::ecrire(planeur, fichier);
    verifier(LecteurFichier::lire(fichier).egale(planeur), "Ecriture puis lecture d'un fichier");
    std::remove(fichier.c_str());

    bool erreurDetectee = false;
    try {
        LecteurFichier::lire("fichier_inexistant.txt");
    } catch (const std::exception&) {
        erreurDetectee = true;
    }
    verifier(erreurDetectee, "Fichier inexistant -> exception");

    std::cout << '\n' << reussis << " reussi(s), " << echoues << " echoue(s)\n";
    return echoues == 0 ? 0 : 1;
}