#include <stdio.h>

#include "player.h"

void player_init(Player *player, const char *name, int team)
{
    player->name = name;
    player->team = team;
    player->hand_count = 0;
}

void player_receive_card(Player *player, Card card)
{
    if (player->hand_count < HAND_SIZE) {
        player->hand[player->hand_count] = card;
        player->hand_count++;
    }
}

void player_print_hand(const Player *player)
{
    printf("\n%s's cards:\n", player->name);

    for (int index = 0; index < player->hand_count; index++) {
        Card card = player->hand[index];

        printf("%d. %s of %s\n",
               index + 1,
               rank_name(card.rank),
               suit_name(card.suit));
    }
}
