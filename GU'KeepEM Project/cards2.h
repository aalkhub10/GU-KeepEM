#ifndef CARDS_H_INCLUDED
#define CARDS_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHUFFLE_COUNT 1000        // how many times cards are swapped around in a shuffle

// enumeration for suits
enum Suit { HEART, DIAMOND, SPADE, CLUB } ;

// data type to store a card. Contains the suit and value of the card, with 1 being Ace, 2-10 being the numbered cards, and 11 for Jack, 12 for Queen, 13 for King
typedef struct card {
    enum Suit suit ;    // suit of the card
    int value ;         // value from 1 (Ace) to 10, then 11, 12, 13 for Jack Queen, King respectively
} Card ;

// a single node in the linked list for a hand/deck
typedef struct node {
    Card *card ;
    struct node *next ;
} Node ;

// Linked list representing a hand (or deck) of cards. Contains size and link to first node of the list
typedef struct hand {
    int size ;          // how many cards are in this hand
    Node *first ;       // pointer to first card in the hand
} Hand ;

// Creates an empty hand and returns a pointer to it
Hand *createHand ( void );

// adds the specified Card to the Hand h. The card is only linked, NOT copied, so must be a dynamically allocated structure. It is added at the end of the hand.
void addCard ( Hand *h, Card *c );

// Gets the card at the specified position (1..size) from the hand, WITHOUT removing it
Card *getCard ( Hand *h, int pos );

// Creates a "deck" of cards and returns a pointer to the new Hand structure. The given number of packs is added to the deck, and the shuffled argument determines if the deck is shuffled prior to being returned
Hand *createDeck ( int numpacks, int shuffled );


// Shuffles the given hand SHUFFLE_COUNT number of times
void shuffle ( Hand *h ) ;

// Puts the string representation of the card with value "val" into s. Eg, "A", "10", "K", etc.
void cardValString ( char s[], int val );



// returns and removes the top card of the hand/deck
Card *getTop ( Hand *h );

// Prints out the card to the specified string
void printCard ( char *str, Card *c );



// Sorts the hand in order of value
void sortHand ( Hand *h );

// Prints the hand to the specified string
void printHand ( char *str, Hand *h );


// Frees all memory for the given Hand structure, including all nodes. If 'delCards' is true, the cards are also free'd, otherwise they are not
void freeHand ( Hand *h, int delCards );

#endif // CARDS_H_INCLUDED
