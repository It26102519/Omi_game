#ifndef GAME_H
#define GAME_H

#include "deck.h"
#include "player.h"

void game_deal_initial_four(const Deck *deck, Player players[PLAYER_COUNT]);
void game_deal_remaining_cards(const Deck *deck, Player players[PLAYER_COUNT]);

Suit game_choose_trump(void);
Suit game_choose_computer_trump(const Player *player);

Card game_choose_human_card(Player *player,
                            int must_follow_suit,
                            Suit lead_suit);

Card game_choose_partner_card(Player *player,
                              const Card played_cards[PLAYER_COUNT],
                              int leader,
                              int turn,
                              Suit lead_suit,
                              Suit trump_suit,
                              int deal_number,
                              int trick_number);

Card game_choose_opponent_card(Player *player,
                               const Card played_cards[PLAYER_COUNT],
                               int leader,
                               int turn,
                               Suit lead_suit,
                               Suit trump_suit);

int game_trick_winner(const Card played_cards[PLAYER_COUNT],
                      Suit lead_suit,
                      Suit trump_suit);

int game_play_full_deal(Player players[PLAYER_COUNT],
                        Suit trump_suit,
                        int first_leader,
                        int deal_number);

#endif
