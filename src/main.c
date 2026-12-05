#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "deck.h"
#include "game.h"
#include "logger.h"
#include "player.h"
#include "score.h"

static void create_players(Player players[PLAYER_COUNT])
{
    player_init(&players[0], "Player 1 (You)", 1);
    player_init(&players[1], "Player 2 (Computer 1)", 2);
    player_init(&players[2], "Player 3 (Computer Partner)", 1);
    player_init(&players[3], "Player 4 (Computer 2)", 2);
}

static void deal_initial_four_cards(const Deck *deck,
                                    Player players[PLAYER_COUNT])
{
    for (int card_number = 0;
         card_number < INITIAL_HAND_SIZE;
         card_number++) {

        for (int player_number = 0;
             player_number < PLAYER_COUNT;
             player_number++) {

            int deck_index =
                card_number * PLAYER_COUNT + player_number;

            player_receive_card(&players[player_number],
                                deck->cards[deck_index]);
        }
    }
}

static Suit select_trump_for_deal(int selector,
                                  Player players[PLAYER_COUNT])
{
    Suit trump_suit;

    printf("\n%s selects the trump suit.\n",
           players[selector].name);

    if (selector == 0) {
        trump_suit = game_choose_trump();
    } else {
        trump_suit = (Suit)(rand() % 4);

        printf("%s selected %s as trump.\n",
               players[selector].name,
               suit_name(trump_suit));
    }

    logger_write("%s selected %s as trump.\n",
                 players[selector].name,
                 suit_name(trump_suit));

    return trump_suit;
}

int main(void)
{
    Score score;
    int trump_selector = 0;

    srand((unsigned int)time(NULL));

    if (!logger_start()) {
        printf("Could not open log file.\n");
        return 1;
    }

    score_init(&score);

    printf("Welcome to Omi!\n");
    logger_write("Omi match started.\n");

    while (score.team1_score < TARGET_SCORE &&
           score.team2_score < TARGET_SCORE) {

        Deck deck;
        Player players[PLAYER_COUNT];
        Suit trump_suit;
        int deal_winner;
        int awarded_points;

        deck_create(&deck);
        deck_shuffle(&deck);

        create_players(players);

        deal_initial_four_cards(&deck, players);

        printf("\n================================\n");
        printf("New deal started.\n");
        printf("Your first four cards:\n");

        player_print_hand(&players[0]);

        trump_suit = select_trump_for_deal(trump_selector,
                                           players);

        game_deal_remaining_cards(&deck, players);

        printf("\nAll eight cards were dealt.\n");

        deal_winner = game_play_full_deal(players,
                                          trump_suit,
                                          trump_selector);

        awarded_points = score_update(
            &score,
            deal_winner,
            players[trump_selector].team
        );

        if (deal_winner == 0) {
            printf("Next deal is a special scoring deal.\n");

            logger_write(
                "Deal draw. Next deal is special scoring.\n"
            );
        } else {
            printf("Team %d receives %d point(s).\n",
                   deal_winner,
                   awarded_points);

            logger_write("Team %d receives %d point(s).\n",
                         deal_winner,
                         awarded_points);
        }

        score_print(&score);

        logger_write("Score - Team 1: %d, Team 2: %d\n",
                     score.team1_score,
                     score.team2_score);

        trump_selector = (trump_selector + 1) % PLAYER_COUNT;
    }

    if (score.team1_score >= TARGET_SCORE) {
        printf("\nTeam 1 wins the match!\n");
        logger_write("Team 1 wins the match.\n");
    } else {
        printf("\nTeam 2 wins the match!\n");
        logger_write("Team 2 wins the match.\n");
    }

    logger_close();

    return 0;
}
