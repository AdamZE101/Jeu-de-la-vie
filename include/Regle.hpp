#pragma once

class Regle {
public:
    virtual ~Regle() = default;
    virtual bool estVivanteApres(bool vivante, int voisinesVivantes) const = 0;
};