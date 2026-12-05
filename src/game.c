#include <stdio.h>

#include "game.h"

Suit game_choose_trump(void)
{
    int choice = 0;

    while (choice < 1 || choice > 4) {
        printf("\nChoose the trump suit:\n");
        printf("1. Clubs\n");
        printf("2. Diamonds\n");
        printf("3. Hearts\n");
        printf("4. Spades\n");
        printf("Enter a number from 1 to 4: ");

        if (scanf("%d", &choice) != 1) {
            choice = 0;

            while (getchar() != '\n') {
            }
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice. Try again.\n");
        }
    }

    return (Suit)(choice - 1);
}

void game_deal_remaining_cards(const Deck *deck,
                               Player players[PLAYER_COUNT])
{
    for (int card_number = 0;
         card_number < INITIAL_HAND_SIZE;
         card_number++) {

        for (int player_number = 0;
             player_number < PLAYER_COUNT;
             player_number++) {

            int deck_index =
                (INITIAL_HAND_SIZE + card_number) * PLAYER_COUNT
                + player_number;

            player_receive_card(&players[player_number],
                                deck->cards[deck_index]);
        }
    }
}
