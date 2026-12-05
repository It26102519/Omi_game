#include <stdio.h>

#include "game.h"
#include "logger.h"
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

static Card game_choose_human_card(Player *player,
                                   int must_follow_suit,
                                   Suit lead_suit)
{
    int choice;
    Card played_card;

    while (1) {
        player_print_hand(player);

        printf("\nChoose a card to play (1-%d): ",
               player->hand_count);

        if (scanf("%d", &choice) == 1 &&
            choice >= 1 &&
            choice <= player->hand_count) {

            Card selected_card = player->hand[choice - 1];

            if (!must_follow_suit ||
                selected_card.suit == lead_suit ||
                !player_has_suit(player, lead_suit)) {

                player_play_card(player,
                                 choice - 1,
                                 &played_card);

                return played_card;
            }

            printf("You must follow the %s suit.\n",
                   suit_name(lead_suit));
        } else {
            printf("Invalid card number. Try again.\n");
        }
    }
}

int  game_play_full_deal(Player players[PLAYER_COUNT],
                         Suit trump_suit,int first_leader)
{
    Card played_cards[PLAYER_COUNT];
    int team_tricks[2] = {0, 0};
    int leader = first_leader;

    for (int trick_number = 1;
         trick_number <= HAND_SIZE;
         trick_number++) {

        Suit lead_suit = CLUBS;
        int winner;

        printf("\n--- Trick %d of %d ---\n",
               trick_number,
               HAND_SIZE);

        for (int turn = 0; turn < PLAYER_COUNT; turn++) {
            int player_index = (leader + turn) % PLAYER_COUNT;
            Player *current_player = &players[player_index];

            if (current_player->team == 1 &&
                player_index == 0) {

                played_cards[player_index] =
                    game_choose_human_card(current_player,
                                           turn > 0,
                                           lead_suit);

            } else if (turn == 0) {
                player_play_card(current_player,
                                 0,
                                 &played_cards[player_index]);

            } else {
                player_play_first_valid_card(
                    current_player,
                    lead_suit,
                    &played_cards[player_index]
                );
            }

            if (turn == 0) {
                lead_suit = played_cards[player_index].suit;
            }

            printf("%s played ", current_player->name);
            game_print_card(played_cards[player_index]);
            printf(".\n");
logger_write("%s played %s of %s\n",
             current_player->name,
             rank_name(played_cards[player_index].rank),
             suit_name(played_cards[player_index].suit));
        }

        winner = game_trick_winner(played_cards,
                                   lead_suit,
                                   trump_suit);

        team_tricks[players[winner].team - 1]++;

        printf("%s wins this trick!\n",
               players[winner].name);
logger_write("%s wins trick %d\n",
             players[winner].name,
             trick_number);
        leader = winner;
    }

    printf("\n=== Deal Result ===\n");
printf("Team 1 (Players 1 and 3): %d tricks\n",
       team_tricks[0]);
printf("Team 2 (Players 2 and 4): %d tricks\n",
       team_tricks[1]);

if (team_tricks[0] > team_tricks[1]) {
    printf("Team 1 wins the deal!\n");

    logger_write("Team 1 wins the deal: %d tricks to %d\n",
                 team_tricks[0],
                 team_tricks[1]);
return 2;
} else if (team_tricks[1] > team_tricks[0]) {
    printf("Team 2 wins the deal!\n");

    logger_write("Team 2 wins the deal: %d tricks to %d\n",
                 team_tricks[1],
                 team_tricks[0]);
return 1;
} else {
    printf("The deal is a draw.\n");

    logger_write("Deal draw: %d tricks each\n",
                 team_tricks[0]);
return 0;
}
}
