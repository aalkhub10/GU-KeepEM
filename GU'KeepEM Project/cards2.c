#include "cards2.h"
#include <stdio.h>


void addCard(Hand *h, Card *c) {
    Node *nodePtr = (Node*)malloc(sizeof(Node));
    nodePtr->card = c;          // Node points to the new card
    nodePtr->next = h->first; // New node points to old head
    h->first = nodePtr;    // Update head to point to new node
    h->size++;             // Increment count
}


Hand *createDeck(int numpacks, int shuffled) {
    Hand *result = createHand();
    Card *c;
    for (int CardsPack = 0; CardsPack < numpacks; CardsPack++) { //
        // Iterate from HEART (0) to CLUB (3)
        for (int suit_int = HEART; suit_int <= CLUB; suit_int++) {
            enum Suit suit = (enum Suit)suit_int;
            for (int value = 2; value <= 14; value++) { // Ace (2) to King (14)
                c = (Card*)malloc(sizeof(Card));
                c->suit = suit;
                c->value = value;
                addCard(result, c);
            }
        }
    }
    if (shuffled) {
        shuffle(result);
    }
    return result;
}


// returns and removes the top card of the hand/deck
Card *getTop(Hand *h) {
    if (!h || !h->first) return NULL;

    // identify / get the top card
    Node *topNode = h->first;
    Card *topCard = topNode->card;
    h->first = topNode->next;
    h->size--;
    free(topNode);
    return topCard;
}


void shuffle(Hand *h) {
    if (!h || h->size < 5) return; // Ensure valid hand with minimum cards
    
    int size = h->size; // Total cards in hand
    Node *current; // Current node pointer
    
    // Repeat shuffle process SHUFFLE_COUNT times
    for (int count = 0; count < SHUFFLE_COUNT; count++) {
        current = h->first; // Reset to start of hand for each shuffle
        
        for (int i = 0; i < size - 1; i++) {
            // Generate random index between i and end
            int j = i + rand() % (size - i);
            
            // Find node at position j
            Node *target = current;
            for (int k = i; k < j; k++) {
                target = target->next;
            }
            
            // Swap cards between current and target nodes
            Card *temp = current->card;
            current->card = target->card;
            target->card = temp;
            
            current = current->next; // Move to next node
        }
    }
}



void printCard(char *str, Card *c) {
    char valStr[10];  // Buffer for card value
    cardValString(valStr, c->value);

    const char *suits[] = {"Hearts", "Diamonds", "Spades", "Clubs"};
    const char *suitStr = suits[c->suit];

    
    strcpy(str, valStr);
    
    strcat(str, " of ");
    // Append the suit
    strcat(str, suitStr);
}

Hand *createHand ( void ){

    Hand *h = (Hand*)malloc ( sizeof ( Hand )) ;
    h->size = 0 ;
    h->first = NULL ;
    return h ;
}

void printHand(char *str, Hand *h) {
    str[0] = '\0'; // Initialize the string as empty

    if (h == NULL || h->first == NULL) {
        return;
    }

    Node *current = h->first;
    int isFirst = 1;

    while (current != NULL) {
        char cardStr[20];
        // Format the current card
        printCard(cardStr, current->card);

        // If it's the first card copy directly to the output string
        if (isFirst) {
            strcpy(str, cardStr);
            isFirst = 0;
            
        // For next cards comma and space before the card
        } else {
            strcat(str, ", ");
            strcat(str, cardStr);
        }

        current = current->next;
    }
}


void sortHand(Hand *h) {
    if (h == NULL || h->size < 2) {
        return;
    }

    Node *sorted = NULL; // Head of the sorted list
    Node *current = h->first;

    while (current != NULL) {
        Node *next = current->next; // Save next before changing current's next

        // insert current into the sorted list
        // sort descending (high to low)
            if (sorted == NULL || current->card->value > sorted->card->value) {
                current->next = sorted;
                sorted = current;
            } else {
                Node *temp = sorted;
                while (temp->next != NULL && current->card->value <= temp->next->card->value) {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }

            current = next;
        }

    // Update the hand's first node to the sorted list
    h->first = sorted;
}




void freeHand(Hand *h, int delCards) {
    if (!h) return;

    Node *current = h->first;
    while (current) {
        Node *next = current->next;
        if (delCards && current->card) {
            free(current->card);
            //current->card = NULL;
        }
        free(current);
        current = next;
    }
    h->size = 0;
    h->first = NULL;
}


void cardValString(char s[], int val) {
    const char *values[] = {
        "2", "3", "4", "5", "6", "7", "8", "9", "10",
        "J", "Q", "K", "A" // Index 12 = "A"
    };

    if (val >= 2 && val <= 14) {
        strcpy(s, values[val - 2]); //
    } else {
        strcpy(s, "?");
    }
}


Card *getCard(Hand *h, int pos) {
    
    Node *current = h->first;
    for (int i = 1; i < pos; i++) {
        current = current->next;
    }

    return current->card;
}
