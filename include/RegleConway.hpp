#pragma once
#include "Regle.hpp"

class RegleConway : public Regle {
public:
    bool estVivanteApres(bool vivante, int voisinesVivantes) const override;
};