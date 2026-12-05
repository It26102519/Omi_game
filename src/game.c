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
static void game_print_card(Card card)
{
    printf("%s of %s",
           rank_name(card.rank),
           suit_name(card.suit));
}

static int game_card_beats(Card challenger,
                           Card current_winner,
                           Suit lead_suit,
                           Suit trump_suit)
{
    if (challenger.suit == trump_suit &&
        current_winner.suit != trump_suit) {
        return 1;
    }

    if (challenger.suit != trump_suit &&
        current_winner.suit == trump_suit) {
        return 0;
    }

    if (challenger.suit == lead_suit &&
        current_winner.suit != lead_suit) {
        return 1;
    }

    if (challenger.suit != lead_suit &&
        current_winner.suit == lead_suit) {
        return 0;
    }

    return challenger.rank > current_winner.rank;
}

int game_trick_winner(const Card played_cards[PLAYER_COUNT],
                      Suit lead_suit,
                      Suit trump_suit)
{
    int winner = 0;

    for (int index = 1; index < PLAYER_COUNT; index++) {
        if (game_card_beats(played_cards[index],
                            played_cards[winner],
                            lead_suit,
                            trump_suit)) {
            winner = index;
        }
    }

    return winner;
}

void game_play_first_trick(Player players[PLAYER_COUNT],
                           Suit trump_suit)
{
    Card played_cards[PLAYER_COUNT];
    Suit lead_suit;
    int choice;
    int winner;

    printf("\n--- First Trick ---\n");

    player_print_hand(&players[0]);

    printf("\nChoose a card to play (1-%d): ",
           players[0].hand_count);

    scanf("%d", &choice);

    if (!player_play_card(&players[0],
                          choice - 1,
                          &played_cards[0])) {
        printf("Invalid card number.\n");
        return;
    }

    lead_suit = played_cards[0].suit;

    printf("Player 1 played ");
    game_print_card(played_cards[0]);
    printf(".\n");

    for (int index = 1; index < PLAYER_COUNT; index++) {
        player_play_first_valid_card(&players[index],
                                     lead_suit,
                                     &played_cards[index]);

        printf("%s played ", players[index].name);
        game_print_card(played_cards[index]);
        printf(".\n");
    }

    winner = game_trick_winner(played_cards,
                               lead_suit,
                               trump_suit);

    printf("\n%s wins the first trick!\n",
           players[winner].name);
}
