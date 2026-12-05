#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "deck.h"

int main(void)
{
    Deck deck;

    srand((unsigned int)time(NULL));

    deck_create(&deck);

    printf("Ordered Omi deck:\n\n");
    deck_print(&deck);

    deck_shuffle(&deck);

    printf("\nShuffled Omi deck:\n\n");
    deck_print(&deck);

    return 0;
}
