//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <time.h>
//#include "cards2.h"
//#include "scoring.h"
//
//#define MAXPLAYERS 8
//#define MINPLAYERS 2
//#define NAMELENGTH 10
//#define COMMUNITY_CARDS 5
//#define SHUFFLE_COUNT 1000
//
//// Global community hand
//Hand *community = NULL;
//
//typedef struct {
//    char* name;
//    int turn_2_play;
//    int balance;
//    int bet;
//    Hand *hand;  // Changed to Hand pointer
//    int dealer;
//    int flag_fold;
//    int out_flag;
//} Player;
//
//Player* poker_player = NULL;
//int *order_of_players = NULL;
//Hand *deck = NULL;
//
//// Function prototypes
//void Hand_game(int number_of_players, int *big_blind, int is_first_hand, int pos_small_blind, int pos_big_blind, int num_hand, int* amount_earned, int* winner_is);
//void Winner_definition(int number_of_players, int *winner_is, int *amount_earned);
//int which_players_remain(int *amount_earned, int number_of_players, int *winner_is);
//void dealCardsToPlayers(int number_of_players);
//int GetNumberOfPlayers(void);
//void PlayerNames(char player_names[][NAMELENGTH], int number_of_players);
//void choose_player_order(int number_of_players);
//int choose_dealer(int number_of_players);
//void initialize_game_state(int number_of_players, int is_dealer, char player_names[][NAMELENGTH], int credits_per_player);
//void cleanup_game_state(int number_of_players);
//void display_current_game(int number_of_players, int current_player, int is_first_hand);
//void Game(int number_of_players, int *small_blind, int *big_blind, int is_dealer, int *winner_is, int *amount_earned);
//void blind_setting(int *small_blind, int *big_blind, int credits_per_player);
//void restart_game(int number_of_players, char player_names[][NAMELENGTH]);
//void ending_display(void);
//
//
//int main(void) {
//    
//    srand((unsigned int)time(NULL));  // Seed ONCE at program start
//    
//    char player_names[MAXPLAYERS][NAMELENGTH]; //for PlayerNames
//    int number_of_players = GetNumberOfPlayers(); // for PlayerNames
//    int credits_per_player;
//    int number_of_game;
//    int current_number_of_players;
//    int big_blind, small_blind, original_big_blind;
//    int current_winner_is, current_amount_earned;
//    char continue_playing;
//    
//    
//    PlayerNames(player_names, number_of_players); // get the names and the number of players
//    
//    printf("Put the number of credits per player: ");
//    scanf("%d", &credits_per_player);
//
//    order_of_players = (int*)malloc(number_of_players * sizeof(int));
//    if (order_of_players == NULL) {
//        printf("Memory allocation failed!\n");
//        exit(1);
//    }
//    choose_player_order(number_of_players);
//    
//    // Choose and print the dealer
//    int who_is_dealer = choose_dealer(number_of_players);
//    //printf("The Dealer is %s \n \n", player_names[who_is_dealer]);
//    
//    
//    // Initialize game state
//    initialize_game_state(number_of_players, who_is_dealer, player_names, credits_per_player);
//    
//    // Blind setting
//    blind_setting(&small_blind, &big_blind, credits_per_player);
//    original_big_blind = big_blind;
//
//    
//    // Display the current game state
//    //display_current_game(number_of_players);
//    
//    //int winner = Game(number_of_players, big_blind);
//    //printf("\n The winner is Player %d: %s \n", winner, poker_player[winner - 1].name);
//    number_of_game = 0;
//    current_number_of_players = number_of_players;
//
//    while(1){
//        big_blind = original_big_blind;
//        Game(number_of_players, &small_blind, &big_blind, who_is_dealer, &current_winner_is, &current_amount_earned);
//        Winner_definition(number_of_players, &current_winner_is, &current_amount_earned);
//        // Show the winner of the current game and how much did he/she earned
//        /*int temp=0;
//        while(*current_winner_is != poker_player[temp].turn_2_play){
//            temp++;
//        }*/
//        number_of_game++;
//        for (int i=0; i<number_of_players; i++){
//            if(poker_player[i].turn_2_play == current_winner_is){                 // it just enter ones
//                printf("The winner of GAME # %d is ... %s!! \n", number_of_game, poker_player[i].name);
//                printf("Congrats!! %s, you have earned %d\n", poker_player[i].name, current_amount_earned);
//                break;
//            }
//        }
//        //temp=0;
//        
//
//        // Take out the Player that are not able to play more
//        for (int i = 0; i < number_of_players; i++) {
//            if (poker_player[i].balance == 0){
//                poker_player[i].out_flag = 1;
//            }
//        }
//
//
//        // Move dealer and small and big blind players to the next and Update Player.turn_2_play and Plyaer.dealer
//
//        // Do you want to continue playing?
//        printf("If you want to continue playing\nY/n\n");
//        do{
//            scanf(" %c", &continue_playing);
//        }
//        while(continue_playing != 'Y' && continue_playing != 'n');
//
//        if (continue_playing == 'n'){
//            // Display ending of the game
//            ending_display();
//            break;
//        }
//        else if (continue_playing == 'Y'){
//            printf("Lets play a new round\n");
//            // Resetting the bets
//            restart_game(number_of_players, player_names);
//        }
//    }
//    
//    // Clean up memory?
//    cleanup_game_state(number_of_players);
//    
//    return 0;
//}
//
//
//
//
//int GetNumberOfPlayers(void){
//    int number_of_players = 0;
//    char input[10];
//    
//    while (number_of_players < MINPLAYERS || number_of_players > MAXPLAYERS) {
//        printf("How many players are there? ");
//        fgets(input, 10, stdin);
//        input[strcspn(input, "\n")] = '\0';
//
//        sscanf(input, "%d", &number_of_players);
//
//        if (number_of_players < 2) {
//
//            printf("Must have at least 2 players! Choose again\n");
//        } else if (number_of_players > MAXPLAYERS) {
//            printf("Maximum of %d players! Choose again\n", MAXPLAYERS);
//        }
//    }
//    
//    return number_of_players;
//}
//
//void PlayerNames(char player_names[][NAMELENGTH], int number_of_players) {
//
//    for (int i = 0; i < number_of_players; i++) {
//
//    char temp[100];
//    while (1) {
//
//    printf("Enter Name for Player Number %d (max %d chars): ", i + 1, NAMELENGTH - 2);
//
//        if (fgets(temp, sizeof(temp), stdin)) {
//            temp[strcspn(temp, "\n")] = '\0';
//
//            if (strlen(temp) > 5) {
//
//                printf("Name too long! Max 5 characters. Try again.\n");
//
//            } else if (strlen(temp) == 0) {
//
//                printf("Name cannot be empty! Try again.\n");
//
//            } else {
//                int duplicate = 0;
//                for (int j = 0; j < i; j++) {
//                    
//                    if (strcmp(temp, player_names[j]) == 0) {
//                        duplicate = 1;
//                        break;
//                    }
//                }
//                if (duplicate) {
//                    
//                    printf("Name already taken! Try a different name.\n");
//                } else {
//                    strncpy(player_names[i], temp, NAMELENGTH);
//                    
//                    break;
//                }
//            }
//        }
//    }
//}
//
//    printf("\nPlayers Entered: \n");
//    for (int i = 0; i < number_of_players; i++) {
//        printf("Player %d is %s\n", i + 1, player_names[i]);
//    }
//}
//
//void choose_player_order(int number_of_players) {
//    int random_number;
//    int index = 0;
//    int flag_store;
//
//
//
//    srand(time(NULL));
//
//    while (index < number_of_players) {
//        random_number = rand() % number_of_players;
//        flag_store = 1; // Assume no duplicate
//
//        // Check only the filled positions (up to current index)
//        for (int i = 0; i < index; i++) {
//            if (random_number == order_of_players[i]) {
//                flag_store = 0; // Duplicate found
//                break;
//            }
//        }
//
//        if (flag_store == 1) {
//            order_of_players[index] = random_number;
//            index++;
//        }
//    }
//}
//
//
//int choose_dealer(int number_of_players){
//    int dealer_index;
//    srand(time(NULL));                              // time(NULL) will generate a different random number each time
//    //dealer_index = (rand() % (number_of_players-1)) +1;     // range begin to end-1
//    dealer_index = rand() % number_of_players;     // range begin to end-1
//
//    return dealer_index;
//}
//
//
//
//
//
//// Deal cards to players and community
//void dealCardsToPlayers(int number_of_players) {
//    // Clear existing community cards (don't free cards - they belong to deck)
//    if (community) {
//        freeHand(community, 0);
//        community = createHand();
//    }
//
//    // Refresh deck and cards
//    if (deck) {
//        freeHand(deck, 1);  // Free cards along with deck
//    }
//    deck = createDeck(1, 1);
//    shuffle(deck);
//
//    // Reset player hands
//    for (int i = 0; i < number_of_players; i++) {
//        // Clear existing hand WITHOUT freeing cards
//        freeHand(poker_player[i].hand, 0);
//        poker_player[i].hand = createHand();
//        
//        // Add NEW cards from current deck
//        for (int j = 0; j < 2; j++) {
//            Card *card = getTop(deck);
//            addCard(poker_player[i].hand, card);
//        }
//    }
//}
//
//void display_current_game(int number_of_players, int current_player, int is_first_hand) {
//    char comm_str[256];
//    
//    if (is_first_hand == 0){
//        printHand(comm_str, community);
//        printf("Community Cards: %s\n\n", comm_str);
//    }
//    
//
//    printf("%-5s %-15s %-10s %-10s %-20s %20s\n", "Turn", "Player", "Balance", "Bet", "Cards", "State");
//    printf("--------------------------------------------------------------------------------------------\n");
//
//    for (int i = 0; i < number_of_players; i++) {
//        char state[10];
//        if (poker_player[i].out_flag == 1){
//            strcpy(state, "OUT");
//        }
//        else {
//            if (poker_player[i].flag_fold == 0){
//                strcpy(state, "ACTIVE");
//            }
//            else{
//                strcpy(state, "FOLD");
//            }
//        }
//
//        char cards_str[256] = "";  // Initialize buffer
//                
//        // Check if the current player is the one whose turn is on
//        if (poker_player[i].turn_2_play == current_player) {
//            if (poker_player[i].hand) {
//                printHand(cards_str, poker_player[i].hand);
//            }
//        } else {
//            // Hide other players' cards
//            if (poker_player[i].hand) {
//                strcpy(cards_str, "** **");
//            }
//        }
//
//        printf("%-5d %-15s %-10d %-10d %-20s %20s\n",
//            i + 1,
//            poker_player[i].name,
//            poker_player[i].balance,
//            poker_player[i].bet,
//            cards_str,
//            state);
//    }
//}
//
//// Initialize players with hands
//void initialize_game_state(int number_of_players, int is_dealer, char player_names[][NAMELENGTH], int credits_per_player) {
//    poker_player = (Player*)malloc(number_of_players * sizeof(Player));
//    if (poker_player == NULL) {
//        printf("Memory allocation failed!\n");
//        exit(1);
//    }
//    
//    for (int i = 0; i < number_of_players; i++) {
//        poker_player[i].name = strdup(player_names[order_of_players[i]]);
//        poker_player[i].hand = createHand();
//        poker_player[i].balance = credits_per_player;
//        poker_player[i].bet = 0;
//        poker_player[i].dealer = (order_of_players[i] == is_dealer);
//        poker_player[i].flag_fold = 0;
//        poker_player[i].out_flag = 0;
//        poker_player[i].turn_2_play = i;  // Initialize turn order
//    }
//    dealCardsToPlayers(number_of_players);
//}
//
//
//int which_players_remain_OUT_FOLD(int *amount_earned, int number_of_players, int *winner_is){
//    int flag_just_one_player = 0;
//
//    int counter_players_fold, counter_player_OUT;
//    counter_players_fold = 0;
//    counter_player_OUT = 0;
//    // Check all the values of Player.flag_fold
//    for (int i=0; i<number_of_players; i++){
//        if(poker_player[i].flag_fold == 1){
//            counter_players_fold++;
//        }
//        else if(poker_player[i].out_flag == 1){
//            counter_player_OUT++;
//        }
//    }
//    // Just one player remains?
//    if (number_of_players-1 == (counter_players_fold + counter_player_OUT)){           // just one player left
//        for (int i=0; i<number_of_players; i++){            // check each player
//            if((poker_player[i].flag_fold == 0) && (poker_player[i].balance > 0)){                 // it just enter ones
//                *winner_is = poker_player[i].turn_2_play;
//                for (int i=0; i<number_of_players; i++){
//                    *amount_earned = *amount_earned + poker_player[i].bet;
//                    flag_just_one_player = 1;
//                }
//            }
//        }
//    }
//    return flag_just_one_player;
//}
//
//int which_players_remain(int *amount_earned, int number_of_players, int *winner_is){
//    int flag_just_one_player = 0;
//
//    int counter_players_fold, counter_player_OUT, counter_player_0_balance;
//    counter_players_fold = 0;
//    counter_player_OUT = 0;
//    counter_player_0_balance= 0;
//    // Check all the values of Player.flag_fold
//    for (int i=0; i<number_of_players; i++){
//        if(poker_player[i].flag_fold == 1){
//            counter_players_fold++;
//        }
//        else if(poker_player[i].balance == 0){
//            counter_player_0_balance++;
//        }
//        else if(poker_player[i].out_flag == 1){
//            counter_player_OUT++;
//        }
//    }
//    // Just one player remains?
//    if (number_of_players-1 == (counter_players_fold + counter_player_0_balance + counter_player_OUT)){           // just one player left
//        for (int i=0; i<number_of_players; i++){            // check each player
//            if((poker_player[i].flag_fold == 0) && (poker_player[i].balance > 0)){                 // it just enter ones
//                *winner_is = poker_player[i].turn_2_play;
//                for (int i=0; i<number_of_players; i++){
//                    *amount_earned = *amount_earned + poker_player[i].bet;
//                    flag_just_one_player = 1;
//                }
//            }
//        }
//    }
//    return flag_just_one_player;
//}
//
//
//void Game(int number_of_players, int *small_blind, int *big_blind, int is_dealer, int *winner_is, int *amount_earned) {
//    int num_hand = 0;
//    int pos_small_blind = -1, pos_big_blind = -1;
//
//    // Initialize community hand
//    community = createHand();
//
//    // Determine dealer and blind positions
//    for (int i = 0; i < number_of_players; i++) {
//        if (poker_player[i].dealer == 1) {
//            // Showing the dealer selected
//            printf("\n******* The Dealer is %s *******\n\n", poker_player[i].name);
//            
//            // Asigning the position of the small and big blinds
//            pos_small_blind = (poker_player[i].turn_2_play + 1) % number_of_players;
//            //pos_big_blind = (poker_player[i].turn_2_play + 2) % number_of_players;
//
//            // Correcting in the case small or big blind player is OUT
//            while (poker_player[pos_small_blind].out_flag == 1) {
//                pos_small_blind = (pos_small_blind + 1) % number_of_players;
//            }
//
//            pos_big_blind = (pos_small_blind + 1) % number_of_players;
//            while (poker_player[pos_big_blind].out_flag == 1) {
//                pos_big_blind = (pos_big_blind + 1) % number_of_players;
//            }
//        }
//    }
//    //printf("small blind is pos %d, and big blind is pos %d", pos_small_blind, pos_big_blind);
//
//    // Assign blind bets
//    for (int i = 0; i < number_of_players; i++) {
//        if (poker_player[i].turn_2_play == pos_small_blind) {
//            if (poker_player[i].balance >= *small_blind){
//                poker_player[i].bet = *small_blind;
//                poker_player[i].balance -= *small_blind;
//            }
//            else{
//                poker_player[i].bet = poker_player[i].balance;
//                poker_player[i].balance = 0;
//            }
//            
//        } else if (poker_player[i].turn_2_play == pos_big_blind) {
//            if (poker_player[i].balance >= *big_blind){
//                poker_player[i].bet = *big_blind;
//                poker_player[i].balance -= *big_blind;
//            }
//            else{
//                poker_player[i].bet = poker_player[i].balance;
//                poker_player[i].balance = 0;
//            }
//        }
//    }
//
//    int is_first_hand = 1;
//    while (num_hand != 3) {
//        Hand_game(number_of_players, big_blind, is_first_hand, pos_small_blind, pos_big_blind, num_hand, amount_earned, winner_is);
//
//        if (is_first_hand == 1){
//            for (int i = 0; i < 3; i++) {
//                Card *card = getTop(deck);
//                addCard(community, card);
//            }
//            community->size = 3; // Explicitly set size
//        }
//        else{
//            Card *card = getTop(deck);
//            addCard(community, card);
//            community->size++;
//        }
//        is_first_hand = 0;
//        num_hand++;
//
//        
//        // Deal community cards
//        /*if (num_hand == 1) { // Flop: 3 cards
//            for (int i = 0; i < 3; i++) {
//                Card *card = getTop(deck);
//                addCard(community, card);
//            }
//            community->size = 3; // Explicitly set size
//        } else if (num_hand > 1) { // Turn/River: 1 card each
//            Card *card = getTop(deck);
//            addCard(community, card);
//            community->size++;
//        }*/
//
//        // Run hand logic with blinds
//    }
//
//    // Determine winner
//    //Winner_definition(number_of_players, winner_is, amount_earned);
//    freeHand(deck, 1); // Free deck after game
//}
//
//
//
//void Hand_game(int number_of_players, int *big_blind, int is_first_hand, int pos_small_blind, int pos_big_blind, int num_hand, int* amount_earned, int* winner_is) {
//    char input;
//    int flag_just_one_player = 0;
//    printf("Press ENTER to continue\n");
//    do {
//        scanf("%c", &input);
//    } while(input != '\n');
//
//    //system("cls");          // clear terminal -> or system("clear");
//    
//    for (int i = 0; i < number_of_players; i++) {
//        if (poker_player[i].flag_fold == 1 || poker_player[i].balance == 0 || poker_player[i].out_flag == 1) {
//            continue; // Skip folded players
//        }
//        if (is_first_hand==1 && (poker_player[i].turn_2_play==pos_small_blind || poker_player[i].turn_2_play==pos_big_blind)){      // except the small and big blind players for the first hand
//            continue;
//        }
//
//        
//        flag_just_one_player = which_players_remain_OUT_FOLD(amount_earned, number_of_players, winner_is);
//        if (flag_just_one_player == 1){
//            return;         //  just one player is currently ACTIVE
//        }
//
//        printf("\nIt's %s's turn to play\n", poker_player[i].name);
//        // Pass the loop index as current_player
//        display_current_game(number_of_players, poker_player[i].turn_2_play, is_first_hand); // display_current_game(number_of_players, poker_player[i].turn_2_play)
//
//        // Ask for an Action (fold, call, raise)
//        char action;
//        printf("\nWhich action would you choose?\n1) Fold\n2) Call(%d)\n3) Raise\n", *big_blind);
//        scanf(" %c", &action);
//        
//        switch (action) {
//            case '1':       // FOLD
//                printf("You have chosen to FOLD\n");
//                poker_player[i].flag_fold = 1;
//                break;
//
//            case '2':       // CALL
//                if (poker_player[i].balance <= *big_blind){
//                    printf("You do not have more credits to match the current blind\n");
//                    printf("You had bet all you got (ALL IN): %d\n", poker_player[i].balance);
//                    poker_player[i].bet = poker_player[i].bet + poker_player[i].balance;
//                    poker_player[i].balance = 0;
//                    break;
//                }
//                printf("You have chosen to CALL the blind of %d\n", *big_blind);
//                poker_player[i].bet = poker_player[i].bet + *big_blind;
//                poker_player[i].balance -= *big_blind;
//                break;
//
//            case '3':       // RAISE
//                if (poker_player[i].balance <= *big_blind){
//                    printf("You do not have more credits to match the current blind\n");
//                    printf("You had bet all you got (ALL IN): %d\n", poker_player[i].balance);
//                    poker_player[i].bet = poker_player[i].bet + poker_player[i].balance;
//                    poker_player[i].balance = 0;
//                    break;
//                }
//                printf("You have chosen to RAISE\n");
//                int temp;
//                do {
//                    printf("How much would you like to raise the current blind of %d?\n", *big_blind);
//                    printf("Insert the new bet: ");
//                    scanf("%d", &temp);
//                    if (temp <= *big_blind) {
//                        printf("Raise must be higher than current blind!\n");
//                    }
//                } while (temp <= *big_blind && temp < poker_player[i].balance);
//                *big_blind = temp;
//                poker_player[i].bet = poker_player[i].bet + *big_blind;
//                poker_player[i].balance -= *big_blind;
//                printf("New blind is now %d\n", *big_blind);
//                break;
//
//            default:
//                printf("Invalid choice, defaulting to FOLD\n");
//                poker_player[i].flag_fold = 1;
//                break;
//        }
//
//        // Show updated state
//        display_current_game(number_of_players, poker_player[i].turn_2_play, is_first_hand);
//        printf("\nPress ENTER to continue to next player...");
//        while (getchar() != '\n');
//        while (getchar() != '\n');
//
//        flag_just_one_player = which_players_remain(amount_earned, number_of_players, winner_is);
//        if (flag_just_one_player == 1){
//            return;         //  just one player is currently ACTIVE
//        }
//        //system("cls");          // clear terminal  ---
//    }
//    printf("\nHand %d finished\n", num_hand+1);
//}
//
//
//
//
//void Winner_definition(int number_of_players, int *winner_is, int *amount_earned) {
//    Score player_score[number_of_players];
//    
//    printf("\nCommunity cards:\n");
//    Node *current = community->first;
//    
//    // Display community cards
//    while (current) {
//        char cardStr[50];
//        printCard(cardStr, current->card);
//        printf("%s   ", cardStr);
//        current = current->next;
//    }
//    printf("\nGame finish\n");
//
//    // Calculate total pot
//    *amount_earned = 0;
//    for (int i = 0; i < number_of_players; i++) {
//        *amount_earned += poker_player[i].bet;
//    }
//
//    // Calculate scores for active players
//    for (int i = 0; i < number_of_players; i++) {
//        if (poker_player[i].out_flag == 0 && poker_player[i].flag_fold == 0) {
//            // Merge player's hand with community cards
//            Hand *merged = createHand();
//            // Add player's cards
//            Node *playerCard = poker_player[i].hand->first;
//            while (playerCard) {
//                addCard(merged, playerCard->card);
//                playerCard = playerCard->next;
//            }
//            // Add community cards
//            Node *communityCard = community->first;
//            while (communityCard) {
//                addCard(merged, communityCard->card);
//                communityCard = communityCard->next;
//            }
//            // Calculate score using merged hand
//            player_score[i] = calculateScore(merged);
//            freeHand(merged, 0); // Do not free the actual cards
//            printf("Player %s has: ", poker_player[i].name);
//            scoring_analisis(&player_score[i]);
//            printf("\n");
//        } else {
//            printf("Player %s has FOLD or is OUT\n", poker_player[i].name);
//        }
//    }
//
//    // Find the first valid player to initialize the winner
//    *winner_is = -1;
//    for (int i = 0; i < number_of_players; i++) {
//        if (poker_player[i].out_flag == 0 && poker_player[i].flag_fold == 0) {
//            *winner_is = i;
//            break;
//        }
//    }
//
//    if (*winner_is == -1) {
//        printf("No valid players remaining!\n");
//        return;
//    }
//
//    // Compare all active players' scores to find the actual winner
//    for (int i = 0; i < number_of_players; i++) {
//        if (poker_player[i].out_flag == 1 || poker_player[i].flag_fold == 1) {
//            continue; // Skip folded or out players
//        }
//        if (compareScores(&player_score[i], &player_score[*winner_is]) > 0) {
//            *winner_is = i;
//        }
//    }
//
//    // Update the winner's balance
//    poker_player[*winner_is].balance += *amount_earned;
//    printf("Player %s wins %d credits!\n", poker_player[*winner_is].name, *amount_earned);
//}
//
//
//
//void cleanup_game_state(int number_of_players) {
//    if (poker_player != NULL) {
//        for (int i = 0; i < number_of_players; i++) {
//            free(poker_player[i].name);
//        }
//        free(poker_player);
//        poker_player = NULL;
//    }
//}
//
//
//
//
//void blind_setting(int *small_blind, int *big_blind, int credits_per_player){
//    do{
//        printf("Put the amount of the big blind: ");
//        scanf(" %d", big_blind);
//    }
//    while(*big_blind > credits_per_player);
//
//    do{
//        printf("Put the amount of the small blind: ");
//        scanf(" %d", small_blind);
//    }
//    while(*small_blind >= *big_blind);
//}
//
//
//
//void restart_game(int number_of_players, char player_names[][NAMELENGTH]){
//   
//
//    for (int i=0; i<number_of_players; i++){
//        // Handle dealer rotation
//        if (poker_player[i].dealer == 1) {
//            poker_player[i].dealer = 0;  // Remove dealer from current player
//            printf("\npre dealer: %d - %s\n",i, poker_player[i].name);
//            
//            // Find next valid dealer
//            //int nextDealer = (i + 1) % number_of_players;
//            int nextDealer = i;
//            while (poker_player[nextDealer+1].out_flag == 1) {
//                nextDealer = (nextDealer + 1) % number_of_players;
//            }
//            printf("post dealer: %d - %s\n",nextDealer, poker_player[nextDealer].name);
//            poker_player[nextDealer].dealer = 1;  // Assign to new dealer
//            break;  // Exit loop after finding new dealer
//        }
//    }
//
//    int temporal_balance[number_of_players];
//    for (int i=0; i<number_of_players; i++){
//        poker_player[i].bet = 0;
//        poker_player[i].flag_fold = 0;
//
//        // Update player name and balance
//        //poker_player[i].name = strdup(player_names[order_of_players[(i+1)%number_of_players]]);
//        poker_player[i].turn_2_play = (poker_player[i].turn_2_play+1)%number_of_players;
//        poker_player[i].name = strdup(player_names[order_of_players[poker_player[i].turn_2_play]]);
//        temporal_balance[i] = poker_player[(i+1)%number_of_players].balance;
//    }
//    for (int i=0; i<number_of_players; i++){
//        poker_player[i].balance = temporal_balance[i];
//        if (poker_player[i].balance == 0){
//            poker_player[i].out_flag = 1;
//        }
//        else{
//            poker_player[i].out_flag = 0;
//        }
//    }
//
//   
//    dealCardsToPlayers(number_of_players);
//}
//
//
//
//void ending_display(void){
//    printf("Thank you for playing, we hope you had fun!\n");
//}
