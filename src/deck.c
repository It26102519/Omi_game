#include <stdio.h>
#include <stdlib.h>

#include "deck.h"

static const char *suit_names[] = {
    "Clubs", "Diamonds", "Hearts", "Spades"
};

static const char *rank_names[] = {
    "7", "8", "9", "10", "J", "Q", "K", "A"
};

void deck_create(Deck *deck)
{
    int index = 0;

    for (int suit = CLUBS; suit <= SPADES; suit++) {
        for (int rank = SEVEN; rank <= ACE; rank++) {
            deck->cards[index].suit = (Suit)suit;
            deck->cards[index].rank = (Rank)rank;
            index++;
        }
    }
}

void deck_shuffle(Deck *deck)
{
    for (int index = DECK_SIZE - 1; index > 0; index--) {
        int random_index = rand() % (index + 1);

        Card temporary = deck->cards[index];
        deck->cards[index] = deck->cards[random_index];
        deck->cards[random_index] = temporary;
    }
}

void deck_print(const Deck *deck)
{
    for (int index = 0; index < DECK_SIZE; index++) {
        Card card = deck->cards[index];

        printf("%2d. %s of %s\n",
               index + 1,
               rank_name(card.rank),
               suit_name(card.suit));
    }
}

const char *suit_name(Suit suit)
{
    return suit_names[suit];
}

const char *rank_name(Rank rank)
{
    return rank_names[rank];
}
