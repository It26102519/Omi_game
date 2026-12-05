#ifndef GAME_H
#define GAME_H

#include "deck.h"
#include "player.h"

Suit game_choose_trump(void);
void game_deal_remaining_cards(const Deck *deck,
                               Player players[PLAYER_COUNT]);
int game_trick_winner(const Card played_cards[PLAYER_COUNT],
                      Suit lead_suit,
                      Suit trump_suit);

void game_play_first_trick(Player players[PLAYER_COUNT],
                           Suit trump_suit);
#endif
