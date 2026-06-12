
#ifndef POKER_H
#define POKER_H

#include "cards2.h"

typedef struct Player {
    char* name;
    int balance;
    int bet;
    Hand* hand;
    int dealer;
    int flag_fold;
    int out_flag;
    int turn_2_play;
} Player;


//typedef struct {
//    //HandType type;
//    int main_value;
//    int secondary_value;
//    int kickers[5];
//} Score;


// Global declarations
extern Player* poker_player;
extern int order_of_players[];

// Function prototypes
void initialize_game_state(int, int, char[][10], int);

#endif
