#ifndef DECK_H
#define DECK_H

#define DECK_SIZE 32

typedef enum {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
} Suit;

typedef enum {
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
} Rank;

typedef struct {
    Suit suit;
    Rank rank;
} Card;

typedef struct {
    Card cards[DECK_SIZE];
} Deck;

void deck_create(Deck *deck);
void deck_shuffle(Deck *deck);
void deck_print(const Deck *deck);

const char *suit_name(Suit suit);
const char *rank_name(Rank rank);

#endif
