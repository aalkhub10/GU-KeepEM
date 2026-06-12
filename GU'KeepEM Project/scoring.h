#ifndef SCORING_H
#define SCORING_H

#include "cards2.h"

typedef enum {
    HIGH_CARD,
    PAIR,
    TWO_PAIR,
    THREE_OF_A_KIND,
    STRAIGHT,
    FLUSH,
    FULL_HOUSE,
    FOUR_OF_A_KIND,
    STRAIGHT_FLUSH,
    ROYAL_FLUSH
} HandType;

typedef struct {
    HandType type;
    int main_value;
    int secondary_value;
    int kickers[5];
} Score;

Score calculateScore(Hand *hand);
Score evaluateBestHand(Hand *hand);
int compareScores(const Score *a, const Score *b);
int scoring_analisis(const Score *s);

#endif // SCORING_H
