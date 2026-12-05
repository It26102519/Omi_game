#ifndef GAME_H
#define GAME_H

#include "deck.h"
#include "player.h"

Suit game_choose_trump(void);
void game_deal_remaining_cards(const Deck *deck,
                               Player players[PLAYER_COUNT]);

#endif
