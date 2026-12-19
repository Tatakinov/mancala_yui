#ifndef MISC_MANCALA_H_
#define MISC_MANCALA_H_

typedef int32_t score_t;
inline int score(score_t s) {
    return s >> 4;
}
inline int move(score_t s) {
    return s & 0x0f;
}
typedef int32_t moves_t;

constexpr size_t kOwnBoardSize  = 7;
constexpr size_t kBoardSize     = kOwnBoardSize * 2;
constexpr size_t kStoneIndex    = 6;

constexpr int next(int c) {
    return 1 - c;
}

constexpr int reverseStoneIndex(int i) {
    return kStoneIndex - i - 1;
}

#endif // MISC_MANCALA_H_
