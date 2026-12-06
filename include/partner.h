#ifndef PARTNER_H
#define PARTNER_H

#include "deck.h"

#define PARTNER_COMM_FILE "logs/partner_comm.txt"

typedef enum {
    PARTNER_BALANCED = 1,
    PARTNER_AGGRESSIVE = 2,
    PARTNER_CONSERVATIVE = 3,
    PARTNER_LEAD_SUIT = 4
} PartnerDirective;

typedef struct {
    int deal_number;
    PartnerDirective directive;
    Suit preferred_suit;
} PartnerMessage;

void partner_init_channel(void);
void partner_prompt_human_signal(int deal_number, Suit trump_suit);
int partner_write_directive(const PartnerMessage *msg);
int partner_read_directive(PartnerMessage *msg);
void partner_log_response(int deal_number,
                          int trick_number,
                          Card played_card,
                          const char *reason);

const char *partner_directive_name(PartnerDirective directive);

#endif
