#include "mancala.h"

#if 0
#define TEST
#endif
#if 1
#define PRUNING
#endif
#if 0
#define STRONG_PRUNING
#endif
#if 1
#define STRONGER_PRUNING
#endif
#include <algorithm>
#include <iostream>
#include <sstream>
#include <unordered_map>

#include "variant_factory.h"

constexpr score_t INFINITE  = 0x00ffffff;

namespace {
    std::unordered_map<std::pair<Mancala, int>, Data, Hash> t_table;
    std::unordered_map<std::pair<Mancala, int>, int, Hash> eval_table;
    std::unordered_map<Mancala, bool> pos_table;
}

score_t Mancala::search_internal(int depth, score_t alpha, score_t beta) {
    if (depth <= 0) {
        return variant_->evaluate(this);
    }

#ifdef TEST
    auto key    = std::make_pair(*this, depth);

    score_t lower   = -INFINITE;
    score_t upper   = INFINITE;
    if (t_table.count(key) > 0) {
        //std::cout << "hit!" << std::endl;
        Data data   = t_table.at(key);
        if (data.lower >= beta) {
            return (data.lower & 0xfffffff0) ^ data.move;
        }
        if (data.upper <= alpha || data.lower == data.upper) {
            return (data.upper & 0xfffffff0) ^ data.move;
        }
        alpha   = std::max(alpha, data.lower);
        beta    = std::min(beta, data.upper);
    }
#endif

#ifdef STRONGER_PRUNING
    auto key    = std::make_pair(*this, depth);
#endif
    auto moves  = variant_->generateMoves(this);
    if ( ! moves) {
        return variant_->evaluate(this);
    }
    // すべての手がalphaより低いときにalphaを返してしまわないように。
    score_t ret = -INFINITE;
    {
        bool has_bonus = false;
        bool has_eval = false;
        auto k1 = std::make_pair(*this, depth - 2);
        for (; moves; moves >>= 4) {
            // moves == 0で判定しているのでmoveはすべて+1してあるので-1
            auto move   = (moves & 0x0f) - 1;
            Mancala child   = *this;
            variant_->lap(&child, move);
            score_t value;
            if (teban() == child.teban()) {
                has_bonus = true;
                //std::cout << "one more!" << std::endl;
                value   = child.search_internal(depth, std::max(alpha, ret), beta);
            }
            else {
#ifdef PRUNING
                // pruning
                if (has_bonus || has_eval) {

                    auto v   = -child.search_internal(1, -beta, -std::max(alpha, ret));
                    if ((variant_->evaluate(this) >> 16) > (v >> 16) + 2) {
                        continue;
                    }
                }
#endif
#ifdef STRONG_PRUNING
                // strong pruning
                auto s1 = variant_->evaluate(this);
                auto s2 = -variant_->evaluate(&child);
                if (has_bonus && (s2 >> 16) - (s1 >> 16) <= 1) {
                    continue;
                }
#endif

#ifdef STRONGER_PRUNING
                // stronger pruning
                if (has_bonus || has_eval) {
                    if (pos_table[child]) {
                        continue;
                    }
                    if (depth >= 6) {
                        auto k2 = std::make_pair(child, depth - 3);
                        if (eval_table.count(k2) == 0) {
                            child.search_internal(depth - 3, -beta, -std::max(alpha, ret));
                        }
                        auto s1 = eval_table[k1];
                        auto s2 = -eval_table[k2];
                        if ((s1 >> 16) - (s2 >> 16) > 2) {
                            pos_table[child] = true;
                            continue;
                        }
                    }
                }
#endif

                value   = -child.search_internal(depth - 1, -beta, -std::max(alpha, ret));
                has_eval = true;
            }
            value   = (value & 0xfffffff0) ^ move;
            if (score(ret) < score(value)) {
                ret = value;
            }
            if (score(ret) >= score(beta)) {
                break;
            }
        }
#ifdef TEST
        if (ret <= alpha) {
            Data data   = {lower, ret, ret & 0x0f};
            t_table[key]  = data;
        }
        else if (ret >= beta) {
            Data data   = {ret, upper, ret & 0x0f};
            t_table[key]  = data;
        }
        else {
            Data data   = {ret, ret, ret & 0x0f};
            t_table[key]  = data;
        }
#endif
#ifdef STRONGER_PRUNING
        eval_table[key] = ret;
#endif
        return ret;
    }
}

void Mancala::setVariant(std::string variant_name) {
    variant_    = VariantFactory::create(variant_name);
    variant_->init(this);
    t_table.clear();
}

void Mancala::setPosition(std::string position) {
    std::istringstream iss(position);
    iss >> teban_;
    teban_--;
    char _;
    iss >> _;
    for (auto& e : pos_) {
        iss >> e;
        iss >> _;
    }
    eval_table.clear();
    pos_table.clear();
}

int Mancala::search(int depth, score_t f) {
    score_t lower   = -INFINITE;
    score_t upper   = INFINITE;
    score_t bound   = f;
    score_t value;
    while (lower < upper) {
        //std::cout << "MTD(f): " << lower << " " << upper << std::endl;
        value = search_internal(depth, bound - 1, bound);
        if (value < bound) {
            upper   = value;
        }
        else {
            lower   = value;
        }
        if (lower == value) {
            bound   = value + 1;
        }
        else {
            bound   = value;
        }
    }
    return value;
}

int Mancala::search(int depth) {
    return search_internal(depth, -INFINITE, INFINITE);
}

