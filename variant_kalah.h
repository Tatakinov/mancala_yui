#ifndef VARIANT_KALAH_MANCALA_H_A
#define VARIANT_KALAH_MANCALA_H_A

#include <cstdint>

#include "variant.h"

class VariantKalah : public Variant {
    public:
        ~VariantKalah() override {}
        void init(Mancala *mancala) override;
        void lap(Mancala *mancala, int index) override;
        moves_t generateMoves(Mancala *mancala) override;
        int evaluate(Mancala *mancala) override;
};

#endif // VARIANT_KALAH_MANCALA_H_A
