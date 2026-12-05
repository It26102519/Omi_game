#ifndef SCORE_H
#define SCORE_H

#define TARGET_SCORE 10

typedef struct {
    int team1_score;
    int team2_score;
    int special_deal_pending;
} Score;

void score_init(Score *score);

int score_update(Score *score,
                 int deal_winner,
                 int trump_selecting_team);

void score_print(const Score *score);

#endif
