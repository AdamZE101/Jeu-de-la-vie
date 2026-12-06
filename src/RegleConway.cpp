#include "RegleConway.hpp"

bool RegleConway::estVivanteApres(bool vivante, int voisinesVivantes) const {
    if (vivante) {
        return voisinesVivantes == 2 || voisinesVivantes == 3;
    }
    return voisinesVivantes == 3;
}