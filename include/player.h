#ifndef PLAYER_H
#define PLAYER_H

#include "deck.h"

#define PLAYER_COUNT 4
#define HAND_SIZE 8
#define INITIAL_HAND_SIZE 4

typedef struct {
    const char *name;
    int team;
    Card hand[HAND_SIZE];
    int hand_count;
} Player;

void player_init(Player *player, const char *name, int team);
void player_receive_card(Player *player, Card card);
int player_has_suit(const Player *player, Suit suit);

int player_play_card(Player *player,
                     int card_index,
                     Card *played_card);

int player_play_first_valid_card(Player *player,
                                 Suit lead_suit,
                                 Card *played_card);



void player_print_hand(const Player *player);

#endif
