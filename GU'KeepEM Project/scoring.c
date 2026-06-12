#include "scoring.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Helper function to get sorted card values in descending order */
static void getSortedValues(Hand *hand, int values[]) {
    Hand *temp = createHand();
    Node *current = hand->first;
    while(current) {
        addCard(temp, current->card);
        current = current->next;
    }
    sortHand(temp); // Sort descending (Ace=14 first)
    
    current = temp->first;
    for(int i = 0; i < 5; i++) {
        values[i] = current->card->value;
        current = current->next;
    }
    freeHand(temp, 0);
}

/* Check if all cards are the same suit */
static int isFlush(Hand *hand) {
    if(hand->size < 5) return 0;
    enum Suit suit = hand->first->card->suit; // records first suit
    Node *current = hand->first->next;
    while(current) {
        if(current->card->suit != suit) return 0;
        current = current->next;
    }
    return 1;
}

// Check for straights
static int isStraight(int values[]) {
    // Normal straight check (14-13-12-11-10)
    int normal = 1;
    for(int i = 0; i < 4; i++) {
        if(values[i] - values[i+1] != 1) {
            normal = 0;
            break;
        }
    }
    if(normal) return 1;

    // Ace-low straight (14-5-4-3-2 → sorted as 5-4-3-2-14)
    return (values[0] == 14 && values[1] == 5 &&
            values[2] == 4 && values[3] == 3 && values[4] == 2);
}

//Main scoring logic
// Helper function to evaluate all possible 5-card combinations from 7 cards
Score evaluateBestHand(Hand *hand) {
    Score best_score = {HIGH_CARD, 0, 0, {0}};
    Card *cards[7];
    int indices[5];
    
    // Convert hand to array for easier access
    Node *current = hand->first;
    for (int i = 0; i < 7; i++) {
        cards[i] = current->card;
        current = current->next;
    }

    // Generate all C(7,5) combinations
    for (int a = 0; a < 3; a++) {
        for (int b = a+1; b < 4; b++) {
            for (int c = b+1; c < 5; c++) {
                for (int d = c+1; d < 6; d++) {
                    for (int e = d+1; e < 7; e++) {
                        Hand *temp = createHand();
                        addCard(temp, cards[a]);
                        addCard(temp, cards[b]);
                        addCard(temp, cards[c]);
                        addCard(temp, cards[d]);
                        addCard(temp, cards[e]);
                        
                        Score current_score = calculateScore(temp);
                        if (compareScores(&current_score, &best_score) > 0) {
                            best_score = current_score;
                        }
                        
                        freeHand(temp, 0);
                    }
                }
            }
        }
    }
    
    return best_score;
}

// Updated calculateScore function (now only evaluates 5-card hands)
Score calculateScore(Hand *hand) {
    Score score = {HIGH_CARD, 0, 0, {0}};
    int values[5], counts[15] = {0};

    getSortedValues(hand, values);
    for(int i = 0; i < 5; i++){
        counts[values[i]]++; // tracks how many times a value appeared
    }

    int flush = isFlush(hand);
    int straight = isStraight(values);

    int four = 0, three = 0, pairs = 0;
    for(int i = 14; i >= 1; i--) {
        if(counts[i] == 4) {
            four = i; // highest value is stored
        }
        else if(counts[i] == 3) {
            three = i;
        }
        else if(counts[i] == 2) {
            pairs++; // number of pairs
        }
    }

    // Hand type detection (same as before)
    if(flush && straight) {
        if (values[0] == 14 && values[1] == 13){
            score.type = ROYAL_FLUSH;
        }
        else{
            score.type = STRAIGHT_FLUSH;
        }
        score.main_value = values[0];
    }
    else if(four) {
        score.type = FOUR_OF_A_KIND;
        score.main_value = four;
    }
    else if(three && pairs) {
        score.type = FULL_HOUSE;
        score.main_value = three;
        for(int i = 14; i >= 1; i--) {
            if(counts[i] == 2) {
                score.secondary_value = i;
                break;
            }
        }
    }
    else if(flush) {
        score.type = FLUSH;
        for(int i = 0; i < 5; i++){
            score.kickers[i] = values[i];
        }
    }
    else if(straight) {
        score.type = STRAIGHT;
        if (values[0] == 14 && values[1] == 5) {
            score.main_value = 5;  // Special case for Ace-low straight (5-4-3-2-A)
        } else {
            score.main_value = values[0];  // Normal case - use highest card value
        }
    }
    else if(three) {
        score.type = THREE_OF_A_KIND;
        score.main_value = three;
    }
    else if(pairs >= 2) {
        score.type = TWO_PAIR;
        int found = 0;
        for(int i = 14; i >= 1; i--) {
            if(counts[i] == 2) {
                if(!found) {
                    score.main_value = i;
                }
                else {
                    score.secondary_value = i;
                }
                if(++found == 2) {
                    break;
                }
            }
        }
    }
    else if(pairs == 1) {
        score.type = PAIR;
        for(int i = 14; i >= 1; i--) {
            if(counts[i] == 2) {
                score.main_value = i;
                break;
            }
        }
    }
    else {
        score.type = HIGH_CARD;
        for(int i = 0; i < 5; i++){
            score.kickers[i] = values[i];
        }
    }

    // Populate kickers
    if(score.type != FLUSH && score.type != HIGH_CARD) {
        int idx = 0;
        for(int i = 0; i < 5; i++) {
            if(values[i] != score.main_value && values[i] != score.secondary_value) {
                score.kickers[idx++] = values[i];
            }
        }
    }
    return score;
}


int compareScores(const Score *a, const Score *b) {
    if(a->type != b->type) return a->type > b->type ? 1 : -1; // Checks if the hands are different types
    if(a->main_value != b->main_value) return a->main_value > b->main_value ? 1 : -1; // Compare Main Values
    if(a->secondary_value != b->secondary_value) return a->secondary_value > b->secondary_value ? 1 : -1;
    for(int i = 0; i < 5; i++) {
        if(a->kickers[i] != b->kickers[i]) return a->kickers[i] > b->kickers[i] ? 1 : -1;
    }
    return 0;
}


int scoring_analisis(const Score *s) {
    int score_of_this_player;
    const char *values[] = {
        "",    // 0
        "",    // 1 (unused)
        "2", "3", "4", "5", "6", "7", "8", "9", "10",
        "Jack", "Queen", "King", "Ace"
    };
    switch(s->type) {
        case HIGH_CARD:
            printf("High Card %s", values[s->kickers[0]]);
            if (strcmp(values[s->kickers[0]], "Ace") == 0){
                score_of_this_player = 0.14;
            }
            else if (strcmp(values[s->kickers[0]], "King") == 0){
                score_of_this_player = 0.13;
            }
            else if (strcmp(values[s->kickers[0]], "Queen") == 0){
                score_of_this_player = 0.12;
            }
            else if (strcmp(values[s->kickers[0]], "Jack") == 0){
                score_of_this_player = 0.11;
            }
            else if (strcmp(values[s->kickers[0]], "10") == 0){
                score_of_this_player = 0.1;
            }
            else if (strcmp(values[s->kickers[0]], "9") == 0){
                score_of_this_player = 0.09;
            }
            else if (strcmp(values[s->kickers[0]], "8") == 0){
                score_of_this_player = 0.08;
            }
            else if (strcmp(values[s->kickers[0]], "7") == 0){
                score_of_this_player = 0.07;
            }
            else if (strcmp(values[s->kickers[0]], "6") == 0){
                score_of_this_player = 0.06;
            }
            else if (strcmp(values[s->kickers[0]], "5") == 0 ){
                score_of_this_player = 0.05;
            }
            else if (strcmp(values[s->kickers[0]], "4") == 0){
                score_of_this_player = 0.04;
            }
            else if (strcmp(values[s->kickers[0]], "3") == 0 ){
                score_of_this_player = 0.03;
            }
            else if (strcmp(values[s->kickers[0]], "2") == 0){
                score_of_this_player = 0.02;
            }
            break;
    
        case PAIR:
            printf("Pair of %ss", values[s->main_value]);
            if (strcmp(values[s->main_value], "Ace") == 0){
                score_of_this_player = 1.14;
            }
            else if (strcmp(values[s->main_value], "King") == 0){
                score_of_this_player = 1.13;
            }
            else if (strcmp(values[s->main_value], "Queen") == 0){
                score_of_this_player = 1.12;
            }
            else if (strcmp(values[s->main_value], "Jack") == 0){
                score_of_this_player = 1.11;
            }
            else if (strcmp(values[s->main_value], "10") == 0){
                score_of_this_player = 1.1;
            }
            else if (strcmp(values[s->main_value], "9") == 0){
                score_of_this_player = 1.09;
            }
            else if (strcmp(values[s->main_value], "8") == 0){
                score_of_this_player = 1.08;
            }
            else if (strcmp(values[s->main_value], "7") == 0){
                score_of_this_player = 1.07;
            }
            else if (strcmp(values[s->main_value], "6") == 0){
                score_of_this_player = 1.06;
            }
            else if (strcmp(values[s->main_value], "5") == 0 ){
                score_of_this_player = 1.05;
            }
            else if (strcmp(values[s->main_value], "4") == 0){
                score_of_this_player = 1.04;
            }
            else if (strcmp(values[s->main_value], "3") == 0 ){
                score_of_this_player = 1.03;
            }
            else if (strcmp(values[s->main_value], "2") == 0){
                score_of_this_player = 1.02;
            }
            break;

        case TWO_PAIR:
            printf("Two Pair: %ss and %ss", values[s->main_value], values[s->secondary_value]);
            if (strcmp(values[s->main_value], "Ace") == 0){
                score_of_this_player = 2.14;
            }
            else if (strcmp(values[s->main_value], "King") == 0){
                score_of_this_player = 2.13;
            }
            else if (strcmp(values[s->main_value], "Queen") == 0){
                score_of_this_player = 2.12;
            }
            else if (strcmp(values[s->main_value], "Jack") == 0){
                score_of_this_player = 2.11;
            }
            else if (strcmp(values[s->main_value], "10") == 0){
                score_of_this_player = 2.1;
            }
            else if (strcmp(values[s->main_value], "9") == 0){
                score_of_this_player = 2.09;
            }
            else if (strcmp(values[s->main_value], "8") == 0){
                score_of_this_player = 2.08;
            }
            else if (strcmp(values[s->main_value], "7") == 0){
                score_of_this_player = 2.07;
            }
            else if (strcmp(values[s->main_value], "6") == 0){
                score_of_this_player = 2.06;
            }
            else if (strcmp(values[s->main_value], "5") == 0 ){
                score_of_this_player = 2.05;
            }
            else if (strcmp(values[s->main_value], "4") == 0){
                score_of_this_player = 2.04;
            }
            else if (strcmp(values[s->main_value], "3") == 0 ){
                score_of_this_player = 2.03;
            }
            else if (strcmp(values[s->main_value], "2") == 0){
                score_of_this_player = 2.02;
            }
            break;

        case THREE_OF_A_KIND:
            printf("Three %ss", values[s->main_value]);
            if (strcmp(values[s->main_value], "Ace") == 0){
                score_of_this_player = 3.14;
            }
            else if (strcmp(values[s->main_value], "King") == 0){
                score_of_this_player = 3.13;
            }
            else if (strcmp(values[s->main_value], "Queen") == 0){
                score_of_this_player = 3.12;
            }
            else if (strcmp(values[s->main_value], "Jack") == 0){
                score_of_this_player = 3.11;
            }
            else if (strcmp(values[s->main_value], "10") == 0){
                score_of_this_player = 3.1;
            }
            else if (strcmp(values[s->main_value], "9") == 0){
                score_of_this_player = 3.09;
            }
            else if (strcmp(values[s->main_value], "8") == 0){
                score_of_this_player = 3.08;
            }
            else if (strcmp(values[s->main_value], "7") == 0){
                score_of_this_player = 3.07;
            }
            else if (strcmp(values[s->main_value], "6") == 0){
                score_of_this_player = 3.06;
            }
            else if (strcmp(values[s->main_value], "5") == 0 ){
                score_of_this_player = 3.05;
            }
            else if (strcmp(values[s->main_value], "4") == 0){
                score_of_this_player = 3.04;
            }
            else if (strcmp(values[s->main_value], "3") == 0 ){
                score_of_this_player = 3.03;
            }
            else if (strcmp(values[s->main_value], "2") == 0){
                score_of_this_player = 3.02;
            }
            break;
            
        case STRAIGHT:
            printf("Straight to %s", values[s->main_value]);
            score_of_this_player = 4;
            break;
        case FLUSH:
            printf("Flush with high card %s", values[s->kickers[0]]);
            score_of_this_player = 5;
            break;
        case FULL_HOUSE:
            printf("Full House: %ss full of %ss", values[s->main_value], values[s->secondary_value]);
            score_of_this_player = 6;
            break;
        case FOUR_OF_A_KIND:
            printf("Four %ss", values[s->main_value]);
            score_of_this_player = 7;
            break;
        case STRAIGHT_FLUSH:
            printf("Straight Flush to %s", values[s->main_value]);
            score_of_this_player = 8;
            break;
        case ROYAL_FLUSH:
            printf("Royal Flush");
            score_of_this_player = 9;
            break;
    }

    return score_of_this_player;
}
