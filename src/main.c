#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "deck.h"
#include "game.h"
#include "logger.h"
#include "partner.h"
#include "player.h"
#include "score.h"

static void create_players(Player players[PLAYER_COUNT])
{
    player_init(&players[0], "Player 1 (You)", 1);
    player_init(&players[1], "Player 2 (Computer 1)", 2);
    player_init(&players[2], "Player 3 (Computer Partner)", 1);
    player_init(&players[3], "Player 4 (Computer 2)", 2);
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
        trump_suit = game_choose_computer_trump(&players[selector]);
    }
        printf("%s selected %s as trump.\n",
               players[selector].name,
               suit_name(trump_suit));
    

    logger_write("%s selected %s as trump.\n",
                 players[selector].name,
                 suit_name(trump_suit));

    return trump_suit;
}

int main(void)
{
    Score score;
    int trump_selector = 0;
    int deal_number = 1;

    srand((unsigned int)time(NULL));

    if (!logger_start()) {
        printf("Could not open log file.\n");
        return 1;
    }

    partner_init_channel();
    score_init(&score);

    printf("Welcome to Omi!\n");
    printf("Team 1: Player 1 (You) & Player 3 (Computer Partner)\n");
    printf("Team 2: Player 2 (Computer 1) & Player 4 (Computer 2)\n");
    printf("First team to %d points wins the match.\n", TARGET_SCORE);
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

        game_deal_initial_four(&deck, players);

        printf("\n================================\n");
        printf("Deal %d started.%s\n",
               deal_number,
               score.special_deal_pending ? " [SPECIAL 2-POINT DEAL]" : "");
        printf("Your first four cards:\n");

        player_print_hand(&players[0]);

        logger_write("\n--- Deal %d ---\n", deal_number);
        trump_suit = select_trump_for_deal(trump_selector, players);

        game_deal_remaining_cards(&deck, players);
        printf("\nAll eight cards were dealt.\n");

        partner_prompt_human_signal(deal_number, trump_suit);

        deal_winner = game_play_full_deal(players,
                                          trump_suit,
                                          trump_selector,
                                          deal_number);

        awarded_points = score_update(
            &score,
            deal_winner,
            players[trump_selector].team
        );

        if (deal_winner == 0) {
            printf("Next deal is a special scoring deal (worth 2 points).\n");
            logger_write("Deal %d draw. Next deal is special scoring.\n",
                         deal_number);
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
        deal_number++;
    }

    if (score.team1_score >= TARGET_SCORE) {
        printf("\nTeam 1 wins the match!\n");
        logger_write("Team 1 wins the match (%d - %d).\n",
                     score.team1_score,
                     score.team2_score);
    } else {
        printf("\nTeam 2 wins the match!\n");
        logger_write("Team 2 wins the match (%d - %d).\n",
                     score.team2_score,
                     score.team1_score);
    }

    logger_close();
    return 0;
}
