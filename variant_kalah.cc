#include <iostream>
#if 1
#define TEST 1
#endif

#include "mancala.h"
#include "misc.h"
#include "variant_kalah.h"

void VariantKalah::init(Mancala *mancala) {
    for (int p = 0; p < 2; p++) {
        mancala->resetStore(p);
        for (int i = 0; i < kStoneIndex; i++) {
            mancala->setStone(p, i, 4);
        }
    }
}

void VariantKalah::lap(Mancala *mancala, int index) {
    bool one_more_turn  = false;
    int p   = mancala->teban();
    int num = mancala->getStone(p, index);
    mancala->setStone(p, index, 0);
    int i = index + 1;
    while (num) {
        while (num > 0 && i < kStoneIndex) {
            mancala->addStone(p, i);
            i++;
            num--;
        }
        if (num > 0 && p == mancala->teban()) {
            mancala->addStore(p);
            num--;
            if (num == 0) {
                //もう一回遊べるドン！
                one_more_turn   = true;
                goto do_last_process;
            }
        }
        if (num > 0) {
            p   = next(p);
            i   = 0;
        }
    }
    {
        // 特殊な石取り
        i--;
        int n   = mancala->getStone(next(p), reverseStoneIndex(i));
        if (p == mancala->teban() &&
                mancala->getStone(p, i) == 1 && n > 0) {
            mancala->setStone(p, i, 0);
            mancala->setStone(next(p), reverseStoneIndex(i), 0);
            mancala->addStore(p, 1 + n);
        }
    }

do_last_process:

    int sum = 0;
    for (int j = 0; j < kStoneIndex; j++) {
        sum += mancala->getStone(0, j);
    }
    if (sum == 0) {
        for (int j = 0; j < kStoneIndex; j++) {
            sum += mancala->getStone(1, j);
            mancala->setStone(1, j, 0);
        }
        mancala->addStore(1, sum);
    }
    sum = 0;
    for (int j = 0; j < kStoneIndex; j++) {
        sum += mancala->getStone(1, j);
    }
    if (sum == 0) {
        for (int j = 0; j < kStoneIndex; j++) {
            sum += mancala->getStone(0, j);
            mancala->setStone(0, j, 0);
        }
        mancala->addStore(0, sum);
    }
    if ( ! one_more_turn) {
        mancala->nextTeban();
    }
    return;
}

moves_t VariantKalah::generateMoves(Mancala *mancala) {
    //std::cout << "generateMoves" << std::endl;
    int p   = mancala->teban();
    moves_t moves   = 0;
#ifdef TEST
    int capture = 0, n_capture = 0;
    int bonus = 0, n_bonus = 0;
    int others = 0;
    for (int i = 0; i < kStoneIndex; i++) {
        int n = mancala->getStone(p, i);
        if (n == 0) {
            continue;
        }
        if (n + i < kStoneIndex && mancala->getStone(p, n) == 0 && mancala->getStone(next(p), kStoneIndex - n - i - 1) > 0) {
            capture <<= 4;
            capture |= (i + 1);
            n_capture++;
        }
        else if (kStoneIndex == n + i) {
            bonus <<= 4;
            bonus |= (i + 1);
            n_bonus++;
        }
        else {
            others <<= 4;
            others |= (i + 1);
        }
        moves = capture ^ (bonus << (4 * n_capture)) ^ (others << (4 * (n_capture + n_bonus)));
    }
#else
    for (int i = 0; i < kStoneIndex; i++) {
        if (mancala->getStone(p, i)) {
            moves <<= 4;
            moves |= (i + 1);
        }
    }
#endif
    return moves;
}

score_t VariantKalah::evaluate(Mancala *mancala) {
    constexpr int store = 5;
    constexpr int under = 1;
    constexpr int just  = 2;
    constexpr int over  = -1;
    int p   = mancala->teban();
    int o   = next(p);
    int eval    = 0;
#if 0
    int p   = 0;
    for (int i = 0; i < kStoneIndex; i++) {
        int n = mancala->getStone(p, i);
        if (n < kStoneIndex - i) {
            eval    += under;
        }
        else if (n == kStoneIndex - i) {
            eval    += just;
        }
        else {
            eval    += over;
        }
    }
    eval    += store * mancala->getStore(p);
    p++;
    for (int i = 0; i < kStoneIndex; i++) {
        int n = mancala->getStone(p, i);
        if (n < kStoneIndex - i) {
            eval    -= under;
        }
        else if (n == kStoneIndex - i) {
            eval    -= just;
        }
        else {
            eval    -= over;
        }
    }
    eval    -= store * mancala->getStore(p);
#else
    eval    += mancala->getStore(p);
    eval    -= mancala->getStore(next(p));
#endif
#if 0
    std::cout << "eval: " << eval << std::endl;
#if 0
    for (int p = 0; p < 2; p++) {
        for (int i = 0; i < kStoneIndex; i++) {
            std::cout << "Stone" << i << ": " << mancala->getStone(p, i) << std::endl;
        }
        std::cout << "Store: " << mancala->getStore(p) << std::endl;;
    }
    std::cout << "------------------------" << std::endl;
#endif
#endif
#if 1
    int n_capture = 0;
    int n_bonus = 0;
    int n_others = 0;
    for (int i = 0; i < kStoneIndex; i++) {
        int n = mancala->getStone(p, i);
        if (n < kStoneIndex && mancala->getStone(p, n) == 0 && mancala->getStone(o, i) > 0) {
            n_capture++;
        }
        else if (kStoneIndex == n + i) {
            n_bonus++;
        }
        else {
            n_others++;
        }
    }
    eval = (eval << 12) ^ (n_bonus << 8) ^ (n_capture << 4) ^ n_others;
#endif
#if 0
    eval <<= 2;
    for (int i = 0; i < kStoneIndex; i++) {
        int n = mancala->getStone(p, i);
        if (n <= kStoneIndex - i) {
            eval += n;
        }
        else {
            eval -= n + i - kStoneIndex;
        }
        n = mancala->getStone(next(p), i);
        if (n <= kStoneIndex - i) {
            eval -= n;
        }
        else {
            eval += n + i - kStoneIndex;
        }
    }
#endif
    // 0x0fにmoveの情報を入れるので空ける
    return eval << 4;
}


