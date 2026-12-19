#ifndef VARIANT_MANCALA_H_A
#define VARIANT_MANCALA_H_A

#include <cstdint>

#include "misc.h"

class Mancala;

class Variant {
    public:
        virtual ~Variant() {};
        virtual void init(Mancala *mancala) = 0;
        virtual void lap(Mancala *mancala, int index) = 0;
        virtual moves_t generateMoves(Mancala *mancala) = 0;
        virtual score_t evaluate(Mancala *mancala) = 0;
};

#endif // VARIANT_MANCALA_H_A
