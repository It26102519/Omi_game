#include <stdio.h>

#include "game.h"
#include "logger.h"
#include "partner.h"

static void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void game_deal_initial_four(const Deck *deck, Player players[PLAYER_COUNT])
{
    for (int card_number = 0;
         card_number < INITIAL_HAND_SIZE;
         card_number++) {
        for (int player_number = 0;
             player_number < PLAYER_COUNT;
             player_number++) {
            int deck_index = card_number * PLAYER_COUNT + player_number;
            player_receive_card(&players[player_number],
                                deck->cards[deck_index]);
        }
    }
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

Suit game_choose_trump(void)
{
    int choice = 0;

    while (choice < 1 || choice > 4) {
        int res;
        printf("\nChoose the trump suit:\n");
        printf("1. Clubs\n");
        printf("2. Diamonds\n");
        printf("3. Hearts\n");
        printf("4. Spades\n");
        printf("Enter a number from 1 to 4: ");

        res = scanf("%d", &choice);
        if (res == EOF) {
            return CLUBS;
        }
        if (res != 1) {
            choice = 0;
            clear_input_buffer();
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice. Try again.\n");
        }
    }

    return (Suit)(choice - 1);
}

Suit game_choose_computer_trump(const Player *player)
{
    int suit_scores[4] = {0, 0, 0, 0};
    int best_suit = 0;

    for (int i = 0; i < player->hand_count; i++) {
        Suit s = player->hand[i].suit;
        suit_scores[s] += 10 + (int)player->hand[i].rank + 1;
    }

    for (int s = 1; s < 4; s++) {
        if (suit_scores[s] > suit_scores[best_suit]) {
            best_suit = s;
        }
    }

    return (Suit)best_suit;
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

static int current_trick_winner(const Card played_cards[PLAYER_COUNT],
                                int leader,
                                int turn,
                                Suit lead_suit,
                                Suit trump_suit)
{
    int winner = leader;

    for (int t = 1; t < turn; t++) {
        int idx = (leader + t) % PLAYER_COUNT;
        if (game_card_beats(played_cards[idx],
                            played_cards[winner],
                            lead_suit,
                            trump_suit)) {
            winner = idx;
        }
    }

    return winner;
}

static int find_lowest_of_suit(const Player *player, Suit suit)
{
    int best_idx = -1;
    for (int i = 0; i < player->hand_count; i++) {
        if (player->hand[i].suit == suit) {
            if (best_idx == -1 ||
                player->hand[i].rank < player->hand[best_idx].rank) {
                best_idx = i;
            }
        }
    }
    return best_idx;
}

static int find_highest_of_suit(const Player *player, Suit suit)
{
    int best_idx = -1;
    for (int i = 0; i < player->hand_count; i++) {
        if (player->hand[i].suit == suit) {
            if (best_idx == -1 ||
                player->hand[i].rank > player->hand[best_idx].rank) {
                best_idx = i;
            }
        }
    }
    return best_idx;
}

static int find_lowest_winning_of_suit(const Player *player,
                                       Suit suit,
                                       Card target,
                                       Suit lead_suit,
                                       Suit trump_suit)
{
    int best_idx = -1;
    for (int i = 0; i < player->hand_count; i++) {
        if (player->hand[i].suit == suit &&
            game_card_beats(player->hand[i], target, lead_suit, trump_suit)) {
            if (best_idx == -1 ||
                player->hand[i].rank < player->hand[best_idx].rank) {
                best_idx = i;
            }
        }
    }
    return best_idx;
}

static int find_lowest_non_trump(const Player *player, Suit trump_suit)
{
    int best_idx = -1;
    for (int i = 0; i < player->hand_count; i++) {
        if (player->hand[i].suit != trump_suit) {
            if (best_idx == -1 ||
                player->hand[i].rank < player->hand[best_idx].rank) {
                best_idx = i;
            }
        }
    }
    if (best_idx != -1) {
        return best_idx;
    }

    best_idx = 0;
    for (int i = 1; i < player->hand_count; i++) {
        if (player->hand[i].rank < player->hand[best_idx].rank) {
            best_idx = i;
        }
    }
    return best_idx;
}

static int find_highest_non_trump(const Player *player, Suit trump_suit)
{
    int best_idx = -1;
    for (int i = 0; i < player->hand_count; i++) {
        if (player->hand[i].suit != trump_suit) {
            if (best_idx == -1 ||
                player->hand[i].rank > player->hand[best_idx].rank) {
                best_idx = i;
            }
        }
    }
    if (best_idx != -1) {
        return best_idx;
    }

    best_idx = 0;
    for (int i = 1; i < player->hand_count; i++) {
        if (player->hand[i].rank > player->hand[best_idx].rank) {
            best_idx = i;
        }
    }
    return best_idx;
}

Card game_choose_human_card(Player *player,
                            int must_follow_suit,
                            Suit lead_suit)
{
    int choice;
    Card played_card;

    while (1) {
        int res;
        player_print_hand(player);

        printf("\nChoose a card to play (1-%d): ",
               player->hand_count);

        res = scanf("%d", &choice);
        if (res == EOF) {
            player_play_first_valid_card(player, lead_suit, &played_card);
            return played_card;
        }

        if (res == 1 &&
            choice >= 1 &&
            choice <= player->hand_count) {
            Card selected_card = player->hand[choice - 1];

            if (!must_follow_suit ||
                selected_card.suit == lead_suit ||
                !player_has_suit(player, lead_suit)) {
                player_play_card(player, choice - 1, &played_card);
                return played_card;
            }

            printf("You must follow the %s suit.\n",
                   suit_name(lead_suit));
        } else {
            clear_input_buffer();
            printf("Invalid card number. Try again.\n");
        }
    }
}

Card game_choose_partner_card(Player *player,
                              const Card played_cards[PLAYER_COUNT],
                              int leader,
                              int turn,
                              Suit lead_suit,
                              Suit trump_suit,
                              int deal_number,
                              int trick_number)
{
    PartnerMessage msg;
    Card played_card;
    int chosen_idx = -1;
    const char *reason = "balanced play";

    partner_read_directive(&msg);

    if (turn == 0) {
        if (msg.directive == PARTNER_LEAD_SUIT) {
            chosen_idx = find_highest_of_suit(player, msg.preferred_suit);
            if (chosen_idx != -1) {
                reason = "leading human preferred suit";
            }
        }
        if (chosen_idx == -1 && msg.directive == PARTNER_CONSERVATIVE) {
            chosen_idx = find_lowest_non_trump(player, trump_suit);
            reason = "conservative lead";
        }
        if (chosen_idx == -1) {
            chosen_idx = find_highest_non_trump(player, trump_suit);
            reason = "leading strong non-trump";
        }
    } else {
        int curr_winner = current_trick_winner(played_cards,
                                               leader,
                                               turn,
                                               lead_suit,
                                               trump_suit);
        int partner_winning = (curr_winner == 0);
        int has_lead = player_has_suit(player, lead_suit);

        if (partner_winning) {
            if (has_lead) {
                chosen_idx = find_lowest_of_suit(player, lead_suit);
                reason = "partner winning, following low";
            } else {
                chosen_idx = find_lowest_non_trump(player, trump_suit);
                reason = "partner winning, discarding low";
            }
        } else {
            Card target = played_cards[curr_winner];

            if (has_lead) {
                chosen_idx = find_lowest_winning_of_suit(
                    player, lead_suit, target, lead_suit, trump_suit);
                if (chosen_idx != -1) {
                    reason = "winning trick in lead suit";
                } else {
                    chosen_idx = find_lowest_of_suit(player, lead_suit);
                    reason = "cannot beat lead, playing low";
                }
            } else {
                if (msg.directive != PARTNER_CONSERVATIVE) {
                    chosen_idx = find_lowest_winning_of_suit(
                        player, trump_suit, target, lead_suit, trump_suit);
                }
                if (chosen_idx != -1) {
                    reason = "trumping to win for team";
                } else {
                    chosen_idx = find_lowest_non_trump(player, trump_suit);
                    reason = "discarding lowest non-trump";
                }
            }
        }
    }

    if (chosen_idx < 0 || chosen_idx >= player->hand_count) {
        player_play_first_valid_card(player, lead_suit, &played_card);
    } else {
        player_play_card(player, chosen_idx, &played_card);
    }

    partner_log_response(deal_number, trick_number, played_card, reason);
    return played_card;
}

Card game_choose_opponent_card(Player *player,
                               const Card played_cards[PLAYER_COUNT],
                               int leader,
                               int turn,
                               Suit lead_suit,
                               Suit trump_suit)
{
    Card played_card;
    int chosen_idx = -1;

    if (turn == 0) {
        chosen_idx = find_highest_non_trump(player, trump_suit);
    } else {
        int curr_winner = current_trick_winner(played_cards,
                                               leader,
                                               turn,
                                               lead_suit,
                                               trump_suit);
        int teammate_winning = (curr_winner == 1 || curr_winner == 3);
        int has_lead = player_has_suit(player, lead_suit);

        if (teammate_winning) {
            if (has_lead) {
                chosen_idx = find_lowest_of_suit(player, lead_suit);
            } else {
                chosen_idx = find_lowest_non_trump(player, trump_suit);
            }
        } else {
            Card target = played_cards[curr_winner];

            if (has_lead) {
                chosen_idx = find_lowest_winning_of_suit(
                    player, lead_suit, target, lead_suit, trump_suit);
                if (chosen_idx == -1) {
                    chosen_idx = find_lowest_of_suit(player, lead_suit);
                }
            } else {
                chosen_idx = find_lowest_winning_of_suit(
                    player, trump_suit, target, lead_suit, trump_suit);
                if (chosen_idx == -1) {
                    chosen_idx = find_lowest_non_trump(player, trump_suit);
                }
            }
        }
    }

    if (chosen_idx < 0 || chosen_idx >= player->hand_count) {
        player_play_first_valid_card(player, lead_suit, &played_card);
    } else {
        player_play_card(player, chosen_idx, &played_card);
    }

    return played_card;
}

int game_play_full_deal(Player players[PLAYER_COUNT],
                        Suit trump_suit,
                        int first_leader,
                        int deal_number)
{
    Card played_cards[PLAYER_COUNT];
    int team_tricks[2] = {0, 0};
    int leader = first_leader;

    for (int trick_number = 1;
         trick_number <= HAND_SIZE;
         trick_number++) {
        Suit lead_suit = CLUBS;
        int winner;

        printf("\n--- Trick %d of %d (Trump: %s | Lead: %s) ---\n",
               trick_number,
               HAND_SIZE,
               suit_name(trump_suit),
               players[leader].name);

        for (int turn = 0; turn < PLAYER_COUNT; turn++) {
            int player_index = (leader + turn) % PLAYER_COUNT;
            Player *current_player = &players[player_index];

            if (player_index == 0) {
                played_cards[player_index] =
                    game_choose_human_card(current_player,
                                           turn > 0,
                                           lead_suit);
            } else if (player_index == 2) {
                played_cards[player_index] =
                    game_choose_partner_card(current_player,
                                             played_cards,
                                             leader,
                                             turn,
                                             lead_suit,
                                             trump_suit,
                                             deal_number,
                                             trick_number);
            } else {
                played_cards[player_index] =
                    game_choose_opponent_card(current_player,
                                              played_cards,
                                              leader,
                                              turn,
                                              lead_suit,
                                              trump_suit);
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

    printf("\n=== Deal %d Result ===\n", deal_number);
    printf("Team 1 (Players 1 and 3): %d tricks\n",
           team_tricks[0]);
    printf("Team 2 (Players 2 and 4): %d tricks\n",
           team_tricks[1]);

    if (team_tricks[0] > team_tricks[1]) {
        printf("Team 1 wins the deal!\n");
        logger_write("Team 1 wins deal %d: %d tricks to %d\n",
                     deal_number,
                     team_tricks[0],
                     team_tricks[1]);
        return 1;
    } else if (team_tricks[1] > team_tricks[0]) {
        printf("Team 2 wins the deal!\n");
        logger_write("Team 2 wins deal %d: %d tricks to %d\n",
                     deal_number,
                     team_tricks[1],
                     team_tricks[0]);
        return 2;
    } else {
        printf("The deal is a draw.\n");
        logger_write("Deal %d draw: %d tricks each\n",
                     deal_number,
                     team_tricks[0]);
        return 0;
    }
}
