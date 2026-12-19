#ifndef VARIANT_NULL_MANCALA_H_A
#define VARIANT_NULL_MANCALA_H_A

#include <cstdint>

#include "variant.h"

class VariantNull : public Variant {
    public:
        ~VariantNull() override {}
        void init(Mancala *mancala) override {};
        void lap(Mancala *mancala, int index) override {};
        moves_t generateMoves(Mancala *mancala) override { return 0; };
        int evaluate(Mancala *mancala) override { return 0; };
};

#endif // VARIANT_NULL_MANCALA_H_A
