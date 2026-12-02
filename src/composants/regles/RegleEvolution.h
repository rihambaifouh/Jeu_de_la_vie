#ifndef RegleEvolution_h
#define RegleEvolution_h

#include <cstddef>

class RegleEvolution
{
public:
    virtual ~RegleEvolution() = default;

    virtual bool calculerEtatSuivant(bool estVivante,
                                     std::size_t voisinesVivantes) const = 0;
};

#endif