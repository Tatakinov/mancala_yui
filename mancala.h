#ifndef MANCALA_MANCALA_H_
#define MANCALA_MANCALA_H_

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "misc.h"
#include "variant.h"

class Mancala {
    private:
        int teban_;
        int pos_[kBoardSize];
        std::shared_ptr<Variant> variant_;
        score_t search_internal(int depth, score_t alpha, score_t beta);
    public:
        Mancala() : teban_(0), pos_() {}
        ~Mancala(){}

        inline bool operator==(const Mancala& rhs) const {
            const Mancala& lhs  = *this;
            if (lhs.teban_ != rhs.teban_) {
                return false;
            }
            for (int i = 0; i < kBoardSize; i++) {
                if (lhs.pos_[i] != rhs.pos_[i]) {
                    return false;
                }
            }
            return true;
        }
        inline bool operator!=(const Mancala& rhs) const {
            const Mancala& lhs  = *this;
            return ! (lhs == rhs);
        }

        int teban() const { return teban_; }
        void nextTeban() { teban_ = next(teban_); }

        int getStone(int player, int index) const {
            return pos_[player * kOwnBoardSize + index];
        }
        void setStone(int player, int index, int num) {
            pos_[player * kOwnBoardSize + index] = num;
        }
        void addStone(int player, int index, int num = 1) {
            pos_[player * kOwnBoardSize + index] += num;
        }

        int getStore(int player) const {
            return pos_[player * kOwnBoardSize + kStoneIndex];
        }
        void resetStore(int player) {
            pos_[player * kOwnBoardSize + kStoneIndex] = 0;
        }
        void addStore(int player, int num = 1) {
            pos_[player * kOwnBoardSize + kStoneIndex] += num;
        }

        void setVariant(std::string variant_name);
        void setPosition(std::string position);
        int search(int depth, score_t f);
        int search(int depth);
};

template<>
struct std::hash<Mancala> {
    inline size_t operator()(const Mancala& m) const {
        size_t hash = m.teban() << 1;
        for (int i = 0; i < kBoardSize; i++) {
            // hack
            hash    = (hash << 2) ^ m.getStone(0, i);
        }
        return hash;
    }
};

struct Hash {
    inline size_t operator()(const std::pair<Mancala, int>& key) const {
        size_t hash = std::hash<Mancala>()(key.first);
        hash = (hash << 4) ^ key.second;
        return hash;
    }
};

struct Data {
    score_t lower, upper, move;
};

#endif // MANCALA_MANCALA_H_
