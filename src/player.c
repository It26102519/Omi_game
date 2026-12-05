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
int player_has_suit(const Player *player, Suit suit)
{
    for (int index = 0; index < player->hand_count; index++) {
        if (player->hand[index].suit == suit) {
            return 1;
        }
    }

    return 0;
}

int player_play_card(Player *player,
                     int card_index,
                     Card *played_card)
{
    if (card_index < 0 || card_index >= player->hand_count) {
        return 0;
    }

    *played_card = player->hand[card_index];

    for (int index = card_index;
         index < player->hand_count - 1;
         index++) {

        player->hand[index] = player->hand[index + 1];
    }

    player->hand_count--;

    return 1;
}

int player_play_first_valid_card(Player *player,
                                 Suit lead_suit,
                                 Card *played_card)
{
    int must_follow_suit = player_has_suit(player, lead_suit);

    for (int index = 0; index < player->hand_count; index++) {
        if (!must_follow_suit ||
            player->hand[index].suit == lead_suit) {

            return player_play_card(player, index, played_card);
        }
    }

    return 0;
}
