#include <stdio.h>

#include "score.h"

void score_init(Score *score)
{
    score->team1_score = 0;
    score->team2_score = 0;
    score->special_deal_pending = 0;
}

int score_update(Score *score,
                 int deal_winner,
                 int trump_selecting_team)
{
    int points;

    if (deal_winner == 0) {
        score->special_deal_pending = 1;
        return 0;
    }

    if (score->special_deal_pending) {
        points = 2;
        score->special_deal_pending = 0;
    } else if (deal_winner == trump_selecting_team) {
        points = 1;
    } else {
        points = 2;
    }

    if (deal_winner == 1) {
        score->team1_score += points;
    } else {
        score->team2_score += points;
    }

    return points;
}

void score_print(const Score *score)
{
    printf("\n=== Match Score ===\n");
    printf("Team 1: %d / %d\n",
           score->team1_score,
           TARGET_SCORE);
    printf("Team 2: %d / %d\n",
           score->team2_score,
           TARGET_SCORE);
}
