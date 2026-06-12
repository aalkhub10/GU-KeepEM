#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cards2.h"
#include "poker.h"
#include "scoring.h"


#define MAXPLAYERS 8
#define MINPLAYERS 2
#define NAMELENGTH 10

Player* poker_player = NULL;
int order_of_players[MAXPLAYERS];


Hand *community = NULL;

Hand *deck = NULL;




int players_acted = 0;

typedef enum { PRE_FLOP, FLOP, TURN, RIVER } BettingRound;
BettingRound current_round = PRE_FLOP;

typedef enum {
    NUM_PLAYERS, PLAYER_NAMES, CREDITS,
    SMALL_BLIND, BIG_BLIND, GAME, RAISE_AMOUNT
} InputState;
InputState current_state = NUM_PLAYERS;


char input_buffer[NAMELENGTH] = {0};
int input_pos = 0;

//int order_of_players[MAXPLAYERS];

int credits_per_player = 0;
int small_blind = 0;
int big_blind = 0;

char player_names[MAXPLAYERS][NAMELENGTH];
int num_players = 0;
int current_player = 0;


void determine_winner();
void choose_player_order(int number_of_players);
void advanceTurn();
void drawCard(float x, float y);
void dealCardsToPlayers(int number_of_players);
void advance_betting_round();

Score calculateScore(Hand *hand);
int compareScores(const Score *a, const Score *b);
void printScore(const Score *s);

int count_active_players();



int choose_dealer(int number_of_players) {
    srand(time(NULL));
    return rand() % number_of_players;
}

// Initialize players with hands
void initialize_game_state(int number_of_players, int is_dealer, char player_names[][NAMELENGTH], int credits) {
    
    poker_player = malloc(number_of_players * sizeof(Player));
    if (poker_player == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    
    // Initialize community cards
    if (community) freeHand(community, 0);
    community = createHand();
    
    for (int i = 0; i < number_of_players; i++) {
        poker_player[i].name = strdup(player_names[order_of_players[i]]);
        poker_player[i].hand = createHand();
        poker_player[i].balance = credits_per_player;
        poker_player[i].bet = 0;
        poker_player[i].dealer = (order_of_players[i] == is_dealer);
        poker_player[i].flag_fold = 0;
        poker_player[i].out_flag = 0;
        poker_player[i].turn_2_play = i;
        poker_player[i].dealer = (i == is_dealer);
    }
    dealCardsToPlayers(number_of_players);
}


void dealCardsToPlayers(int number_of_players) {
    // Clear existing community cards
    if (community) {
        freeHand(community, 0);
    }
    community = createHand();
    
    // Refresh deck and cards
    if (deck) {
        freeHand(deck, 1);
    }
    deck = createDeck(1, 1);
    shuffle(deck);
    
    // Deal to players
    for (int i = 0; i < number_of_players; i++) {
        freeHand(poker_player[i].hand, 0);
        poker_player[i].hand = createHand();
        
        // Deal 2 cards to each player
        for (int j = 0; j < 2; j++) {
            Card *card = getTop(deck);
            addCard(poker_player[i].hand, card);
        }
    }
    
    // Predeal comm cards theyll be revealed later
    for (int i = 0; i < 5; i++) {
        Card *card = getTop(deck);
        addCard(community, card);
    }
    
    current_round = PRE_FLOP;
}


void advance_betting_round() {
    printf("Advancing to round: %d\n", current_round);
    
    if(current_round != RIVER) {
        switch(current_round) {
            case PRE_FLOP: current_round = FLOP; break;
            case FLOP: current_round = TURN; break;
            case TURN: determine_winner(); current_round = RIVER; break;
            case RIVER: determine_winner(); break;
        }
    }
}



void drawCardWithDetails(float x, float y, Card *card) {
    // Draw card background
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + 0.15, y);
    glVertex2f(x + 0.15, y - 0.6);
    glVertex2f(x, y - 0.6);
    glEnd();
    
    if (!card) return;
    
    // Value and suit strings
    char valStr[10];
    cardValString(valStr, card->value);
    const char *suitStr = "";
    switch (card->suit) {
        case HEART: suitStr = "H"; break;
        case DIAMOND: suitStr = "D"; break;
        case SPADE: suitStr = "S"; break;
        case CLUB: suitStr = "C"; break;
    }
    
    // Draw value and suit
    glColor3f(0.0, 0.0, 0.0);
    glRasterPos2f(x + 0.02, y - 0.1);
    for (const char *c = valStr; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    glRasterPos2f(x + 0.02, y - 0.2);
    for (const char *c = suitStr; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
}



void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    
    const char *prompt = "";
    char dynamic_prompt[10];
    
    switch(current_state) {
        case NUM_PLAYERS:
            prompt = "Number of players (2-8): ";
            break;
            
        case PLAYER_NAMES:
            snprintf(dynamic_prompt, sizeof(dynamic_prompt),
                     "Player %d Name: ", current_player+1);
            prompt = dynamic_prompt;
            break;
            
        case CREDITS:
            prompt = "Credits per player: ";
            break;
            
        case BIG_BLIND:
            prompt = "Big blind amount: ";
            break;
            
        case SMALL_BLIND:
            prompt = "Small blind amount: ";
            break;
            
            
        case RAISE_AMOUNT: {
            glColor3f(1.0, 1.0, 1.0);
            glRasterPos2f(-0.5, 0.3);
            const char *raisePrompt = "Enter raise amount: ";
            for (const char *c = raisePrompt; *c; c++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
            }
            
            
            
            glRasterPos2f(-0.5, 0.0);
            for(int i = 0; input_buffer[i]; i++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, input_buffer[i]);
            }
            break;
        }
            
            
            
        case GAME: {
            int actual_player = order_of_players[current_player];
            
            // Render community cards
            glColor3f(1.0, 1.0, 1.0);
            glRasterPos2f(-0.7, 0.6);
            const char *communityStr = "Community Cards:";
            for (const char *c = communityStr; *c; c++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
            }
            
            // Current player info
            glColor3f(1.0, 1.0, 0.0);
            char currentInfo[100];
            snprintf(currentInfo, sizeof(currentInfo), "%s: $%d  Bet: $%d",
                     poker_player[actual_player].name,
                     poker_player[actual_player].balance,
                     poker_player[actual_player].bet);
            glRasterPos2f(-0.9, 0.8);
            for (const char *c = currentInfo; *c; c++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
            }
            
            // Other players' info
            glColor3f(0.0, 0.0, 1.0);
            
            
            
            for (int i = 0; i < num_players; i++) {
                
                
                
//                glColor3f(1.0, 1.0, 0.0);
//                char data = "Player Info";
//                glRasterPos2f(-0.7, 0.6);
//                for (const char *c = data; *c; c++) {
//                    glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
//                }
                
                if(i == actual_player) continue;
                char info[100];
                snprintf(info, sizeof(info), "%s: $%d",
                         poker_player[i].name, poker_player[i].balance);
                glRasterPos2f(-0.7, 0.3 - i*0.07);
                for (const char *c = info; *c; c++) {
                    glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
                }
            }
            
            // Community cards display
            float x_pos = -0.5;
            float y_pos = 0.5;
            Node *curr = community->first;
            int cards_to_show = 0;
            
            switch (current_round) {
                case PRE_FLOP: cards_to_show = 0; break;
                case FLOP: cards_to_show = 3; break;
                case TURN: cards_to_show = 4; break;
                case RIVER: cards_to_show = 5; break;
            }
            
            // Draw revealed community cards
            for (int i = 0; i < cards_to_show && curr != NULL; i++) {
                drawCardWithDetails(x_pos + (i * 0.2), y_pos, curr->card);
                curr = curr->next;
            }
            
            
            if(current_round == RIVER) {
                glColor3f(1.0, 1.0, 1.0);
                glRasterPos2f(-0.5, -0.5);
                const char *winnerText = "Winner determined! Check console for details.";
                for(const char *c = winnerText; *c; c++) {
                    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
                }
            }
            
            
            // Draw card backs for unrevealed
            for (int i = cards_to_show; i < 5; i++) {
                glColor3f(0.5, 0.5, 0.5);
                glBegin(GL_QUADS);
                glVertex2f(x_pos + (i * 0.2), y_pos);
                glVertex2f(x_pos + (i * 0.2) + 0.15, y_pos);
                glVertex2f(x_pos + (i * 0.2) + 0.15, y_pos - 0.6);
                glVertex2f(x_pos + (i * 0.2), y_pos - 0.6);
                glEnd();
            }
            
            // Player's hand display
            glColor3f(1.0, 1.0, 1.0);
            glRasterPos2f(-0.7, -0.7);
            const char *handLabel = "Your Hand:";
            for (const char *c = handLabel; *c; c++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
            }
            
            // player cards
            if (poker_player[actual_player].hand) {
                Node *card1 = poker_player[actual_player].hand->first;
                Node *card2 = card1 ? card1->next : NULL;
                if (card1) drawCardWithDetails(-0.5, -0.75, card1->card);
                if (card2) drawCardWithDetails(-0.3, -0.75, card2->card);
            }
            
            // Action prompt
            glColor3f(0.0, 1.0, 0.0);
            glRasterPos2f(-0.9, -0.8);
            const char *actionPrompt = "Actions: 1-Fold | 2-Call | 3-Raise";
            for (const char *c = actionPrompt; *c; c++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
            }
            break;
        }
    }
    
    
    if (current_state != GAME && current_state != RAISE_AMOUNT) {
        // Draw main prompt
        glRasterPos2f(-0.5, 0.3);
        for(const char *c = prompt; *c; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
        }
        
        // Draw input buffer
        glRasterPos2f(-0.5, 0.0);
        for(int i = 0; input_buffer[i]; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, input_buffer[i]);
        }
    }
    
    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    
    printf("Key pressed: %c\n", key);
    
    if(key == 13) { // Enter key
        switch(current_state) {
            case NUM_PLAYERS: {
                
                printf("Current game state: %d\n", current_state);
                
                
                int np = atoi(input_buffer);
                if(np >= MINPLAYERS && np <= MAXPLAYERS) {
                    num_players = np;
                    current_state = PLAYER_NAMES;
                    current_player = 0;
                    memset(input_buffer, 0, sizeof(input_buffer));
                    input_pos = 0;
                }
                break;
            }
                
            case PLAYER_NAMES: {
                
                printf("Current game state: %d\n", current_state);
                
                
                if(strlen(input_buffer) > 0 && strlen(input_buffer) <= 5) {
                    strncpy(player_names[current_player], input_buffer, NAMELENGTH);
                    current_player++;
                    if(current_player >= num_players) {
                        current_state = CREDITS;
                    }
                    memset(input_buffer, 0, sizeof(input_buffer));
                    input_pos = 0;
                }
                break;
            }
                
            case CREDITS: {
                
                printf("Current game state: %d\n", current_state);
                
                
                int credits = atoi(input_buffer);
                if(credits > 0) {
                    credits_per_player = credits;
                    current_state = BIG_BLIND;
                    memset(input_buffer, 0, sizeof(input_buffer));
                    input_pos = 0;
                }
                break;
            }
                
            case BIG_BLIND: {
                
                printf("Current game state: %d\n", current_state);
                
                
                int bb = atoi(input_buffer);
                if(bb > 0 && bb <= credits_per_player) {
                    big_blind = bb;
                    current_state = SMALL_BLIND;
                    memset(input_buffer, 0, sizeof(input_buffer));
                    input_pos = 0;
                }
                break;
            }
                
            case SMALL_BLIND: {
                
                
                printf("Current game state: %d\n", current_state);
                
                
                int sb = atoi(input_buffer);
                if(sb > 0 && sb < big_blind) {
                    small_blind = sb;
                    choose_player_order(num_players);
                    initialize_game_state(num_players, 0, player_names, credits_per_player);
                    
                    int dealer_index = 0;
                    int pos_small_blind = (dealer_index + 1) % num_players;
                    int pos_big_blind = (pos_small_blind + 1) % num_players;
                    
                    // Deduct small blind
                    for(int i = 0; i < num_players; i++) {
                        if(poker_player[i].turn_2_play == pos_small_blind) {
                            poker_player[i].bet = small_blind;
                            poker_player[i].balance -= small_blind;
                        }
                    }
                    
                    // Deduct big blind
                    for(int i = 0; i < num_players; i++) {
                        if(poker_player[i].turn_2_play == pos_big_blind) {
                            poker_player[i].bet = big_blind;
                            poker_player[i].balance -= big_blind;
                        }
                    }
                    
                    current_state = GAME;
                    memset(input_buffer, 0, sizeof(input_buffer));
                    input_pos = 0;
                }
                break;
            }
                
                
                
                
            case RAISE_AMOUNT: {
                
                
                
                int actual_player = order_of_players[current_player];
                int raise_amount = atoi(input_buffer);
                if (raise_amount > big_blind) {
                    if (poker_player[actual_player].balance >= raise_amount) {
                        poker_player[actual_player].bet += raise_amount;
                        poker_player[actual_player].balance -= raise_amount;
                        big_blind = raise_amount;
                    } else {
                        poker_player[actual_player].bet += poker_player[actual_player].balance;
                        poker_player[actual_player].balance = 0;
                        poker_player[actual_player].out_flag = 1;
                    }
                    advanceTurn();
                }
                current_state = GAME;
                memset(input_buffer, 0, sizeof(input_buffer));
                input_pos = 0;
                break;
            }
                
                
                
                
            case GAME:
                
                printf("In GAME state (%d)\n", GAME);
                
                advance_betting_round();
                
                
                if (key == '1' || key == '2' || key == '3') {
                    if (!poker_player[current_player].flag_fold && !poker_player[current_player].out_flag) {
                        players_acted++;
                    }
                    
                    // manually change round
                } else if (key == ' ') {
                    advance_betting_round();
                }
                break;
                
                
        }
    }
    
    
    else if (key == 8 && input_pos > 0) { // Backspace
        input_buffer[--input_pos] = '\0';
    } else if (current_state == GAME) {
        if (key == '1') { // Fold
            int actual_player = order_of_players[current_player];
            poker_player[actual_player].flag_fold = 1;
            advanceTurn();
        } else if (key == '2') { // Call
            int actual_player = order_of_players[current_player];
            int current_blind = big_blind;
            if (poker_player[actual_player].balance >= current_blind) {
                poker_player[actual_player].bet += current_blind;
                poker_player[actual_player].balance -= current_blind;
            } else {
                poker_player[actual_player].bet += poker_player[actual_player].balance;
                poker_player[actual_player].balance = 0;
                poker_player[actual_player].out_flag = 1;
            }
            advanceTurn();
        } else if (key == '3') { // Raise
            current_state = RAISE_AMOUNT;
            memset(input_buffer, 0, sizeof(input_buffer));
            input_pos = 0;
        }
    } else if (current_state == RAISE_AMOUNT) {
        if ( input_pos < NAMELENGTH) {
            input_buffer[input_pos++] = key;
        }
    } else if (input_pos < NAMELENGTH) {
        input_buffer[input_pos++] = key;
    }
    
    glutPostRedisplay();
}

void choose_player_order(int number_of_players) {
    int index = 0;
    srand(time(NULL));
    
    while(index < number_of_players) {
        int random_number = rand() % number_of_players;
        int duplicate = 0;
        
        for(int i = 0; i < index; i++) {
            if(random_number == order_of_players[i]) {
                duplicate = 1;
                break;
            }
        }
        
        if(!duplicate) {
            order_of_players[index++] = random_number;
        }
    }
}




int count_active_players() {
    int count = 0;
    for (int i = 0; i < num_players; i++) {
        if (!poker_player[i].flag_fold && !poker_player[i].out_flag) {
            count++;
        }
    }
    return count > 0 ? count : 1; // Ensure we don't return 0
}




void determine_winner() {
    // Calculate total pot
    int pot = 0;
    for(int i = 0; i < num_players; i++) {
        pot += poker_player[i].bet;
    }
    
    // Calculate scores for active players
    Score player_score[MAXPLAYERS];
    int active_players[MAXPLAYERS];
    int active_count = 0;
    
    for(int i = 0; i < num_players; i++) {
        if(!poker_player[i].flag_fold && !poker_player[i].out_flag) {
            // Merge player hand with community cards
            Hand *merged = createHand();
            
            // Add player cards
            Node *player_card = poker_player[i].hand->first;
            while(player_card) {
                addCard(merged, player_card->card);
                player_card = player_card->next;
            }
            
            // Add community cards
            Node *community_card = community->first;
            while(community_card) {
                addCard(merged, community_card->card);
                community_card = community_card->next;
            }
            
            player_score[i] = calculateScore(merged);
            freeHand(merged, 0);
            active_players[active_count++] = i;
        }
    }
    
    // Find winner
    int winner_index = active_players[0];
    for(int i = 1; i < active_count; i++) {
        int cmp = compareScores(&player_score[active_players[i]], &player_score[winner_index]);
        if(cmp > 0) {
            winner_index = active_players[i];
        }
        else if(cmp == 0) {

            for(int k = 0; k < 5; k++) {
                if(player_score[active_players[i]].kickers[k] > player_score[winner_index].kickers[k]) {
                    winner_index = active_players[i];
                    break;
                }
            }
        }
    }
    
    // Award pot to winner
    poker_player[winner_index].balance += pot;
    
    // Reset game state
    current_round = PRE_FLOP;
    for(int i = 0; i < num_players; i++) {
        poker_player[i].bet = 0;
        poker_player[i].flag_fold = 0;
    }
    
    // Redraw community cards
    freeHand(community, 0);
    community = createHand();
    dealCardsToPlayers(num_players);
    
    // Display winner info
    printf("\nWinner: %s with ", poker_player[winner_index].name);
    scoring_analisis(&player_score[winner_index]);
    printf("\n");
}


void advanceTurn() {
    int attempts = 0;
    int next_order_index = (current_player + 1) % num_players;
    
    while (attempts < num_players) {
        int actual_player_index = order_of_players[next_order_index];
        
        if (!poker_player[actual_player_index].flag_fold &&
            !poker_player[actual_player_index].out_flag) {
            current_player = next_order_index;
            return;
        }
        
        next_order_index = (next_order_index + 1) % num_players;
        attempts++;
    }
}





int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutCreateWindow("Poker Game");
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glutMainLoop();
    return 0;
}
