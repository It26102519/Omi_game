#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

#include "logger.h"
#include "partner.h"

static void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

const char *partner_directive_name(PartnerDirective directive)
{
    switch (directive) {
    case PARTNER_BALANCED:
        return "Balanced (Auto)";
    case PARTNER_AGGRESSIVE:
        return "Aggressive (Win tricks / use trumps)";
    case PARTNER_CONSERVATIVE:
        return "Conservative (Save trumps / play low)";
    case PARTNER_LEAD_SUIT:
        return "Lead Preferred Suit";
    default:
        return "Balanced (Auto)";
    }
}

void partner_init_channel(void)
{
    FILE *fp;

    if (mkdir("logs", 0755) != 0 && errno != EEXIST) {
        return;
    }

    fp = fopen(PARTNER_COMM_FILE, "w");
    if (fp != NULL) {
        fprintf(fp, "# Omi Partner Communication Channel\n");
        fprintf(fp, "0 %d %d\n", (int)PARTNER_BALANCED, (int)CLUBS);
        fclose(fp);
    }
}

int partner_write_directive(const PartnerMessage *msg)
{
    FILE *fp = fopen(PARTNER_COMM_FILE, "w");
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "# Omi Partner Communication Channel\n");
    fprintf(fp, "%d %d %d\n",
            msg->deal_number,
            (int)msg->directive,
            (int)msg->preferred_suit);
    fclose(fp);
    return 1;
}

int partner_read_directive(PartnerMessage *msg)
{
    FILE *fp = fopen(PARTNER_COMM_FILE, "r");
    int deal = 0;
    int dir = (int)PARTNER_BALANCED;
    int suit = (int)CLUBS;
    char line[256];

    msg->deal_number = 0;
    msg->directive = PARTNER_BALANCED;
    msg->preferred_suit = CLUBS;

    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }
        if (sscanf(line, "%d %d %d", &deal, &dir, &suit) == 3) {
            msg->deal_number = deal;
            if (dir >= PARTNER_BALANCED && dir <= PARTNER_LEAD_SUIT) {
                msg->directive = (PartnerDirective)dir;
            }
            if (suit >= CLUBS && suit <= SPADES) {
                msg->preferred_suit = (Suit)suit;
            }
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void partner_prompt_human_signal(int deal_number, Suit trump_suit)
{
    PartnerMessage msg;
    int choice = 0;

    msg.deal_number = deal_number;
    msg.directive = PARTNER_BALANCED;
    msg.preferred_suit = trump_suit;

    printf("\n--- Partner Signal (File: %s) ---\n", PARTNER_COMM_FILE);
    printf("Send a strategy signal to Player 3 (Computer Partner):\n");
    printf("1. Balanced (Auto)\n");
    printf("2. Aggressive (Win tricks / use trumps)\n");
    printf("3. Conservative (Save trumps / play low)\n");
    printf("4. Lead a preferred suit when leading\n");
    printf("Enter choice (1-4): ");

    while (1) {
        int res = scanf("%d", &choice);
        if (res == EOF) {
            choice = 1;
            break;
        }
        if (res == 1 && choice >= 1 && choice <= 4) {
            break;
        }
        clear_input_buffer();
        printf("Invalid choice. Enter a number from 1 to 4: ");
    }

    msg.directive = (PartnerDirective)choice;

    if (msg.directive == PARTNER_LEAD_SUIT) {
        int suit_choice = 0;
        printf("Select preferred suit to lead (1. Clubs, 2. Diamonds, 3. Hearts, 4. Spades): ");
        while (1) {
            int res = scanf("%d", &suit_choice);
            if (res == EOF) {
                suit_choice = 1;
                break;
            }
            if (res == 1 && suit_choice >= 1 && suit_choice <= 4) {
                break;
            }
            clear_input_buffer();
            printf("Invalid suit. Enter a number from 1 to 4: ");
        }
        msg.preferred_suit = (Suit)(suit_choice - 1);
    }

    if (partner_write_directive(&msg)) {
        if (msg.directive == PARTNER_LEAD_SUIT) {
            printf("Signal saved: %s (%s)\n",
                   partner_directive_name(msg.directive),
                   suit_name(msg.preferred_suit));
            logger_write("Partner signal (Deal %d): %s (%s)\n",
                         deal_number,
                         partner_directive_name(msg.directive),
                         suit_name(msg.preferred_suit));
        } else {
            printf("Signal saved: %s\n", partner_directive_name(msg.directive));
            logger_write("Partner signal (Deal %d): %s\n",
                         deal_number,
                         partner_directive_name(msg.directive));
        }
    }
}

void partner_log_response(int deal_number,
                          int trick_number,
                          Card played_card,
                          const char *reason)
{
    FILE *fp = fopen(PARTNER_COMM_FILE, "a");
    if (fp != NULL) {
        fprintf(fp, "# Deal %d Trick %d Partner played %s of %s (%s)\n",
                deal_number,
                trick_number,
                rank_name(played_card.rank),
                suit_name(played_card.suit),
                reason);
        fclose(fp);
    }

    logger_write("Partner decision (Deal %d, Trick %d): %s of %s [%s]\n",
                 deal_number,
                 trick_number,
                 rank_name(played_card.rank),
                 suit_name(played_card.suit),
                 reason);
}
