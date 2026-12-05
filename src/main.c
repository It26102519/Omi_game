#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "deck.h"
#include "player.h"
#include "game.h"
#include "logger.h"
int main(void)
{
    Deck deck;
    Player players[PLAYER_COUNT];

    srand((unsigned int)time(NULL));

 if (!logger_start()) {
    printf("Could not open log file.\n");
    return 1;
}
    deck_create(&deck);
    deck_shuffle(&deck);

    player_init(&players[0], "Player 1 (You)", 1);
    player_init(&players[1], "Player 2 (Computer 1)", 2);
    player_init(&players[2], "Player 3 (Computer Partner)", 1);
    player_init(&players[3], "Player 4 (Computer 2)", 2);

    /* First four cards for every player */
    for (int card_number = 0; card_number < INITIAL_HAND_SIZE; card_number++) {
        for (int player_number = 0; player_number < PLAYER_COUNT; player_number++) {
            int deck_index = card_number * PLAYER_COUNT + player_number;

            player_receive_card(&players[player_number],
                                deck.cards[deck_index]);
        }
    }

    printf("Welcome to Omi!\n");
printf("First four cards were dealt to each player.\n");

player_print_hand(&players[0]);

Suit trump_suit = game_choose_trump();

printf("\nTrump suit is: %s\n", suit_name(trump_suit));

game_deal_remaining_cards(&deck, players);

printf("\nAll eight cards were dealt.\n");
player_print_hand(&players[0]);
game_play_full_deal(players, trump_suit);
logger_close();
    return 0;
}
