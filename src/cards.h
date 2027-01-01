#ifndef ERTSOLV_CARDS_H
#define ERTSOLV_CARDS_H

#include <gint/display.h>

#define ERT_CARD_COUNT 16

typedef struct {
    const char *tag;
    const bopti_image_t *img;
} ErtCard;

const ErtCard *ert_cards_get(int idx);

#endif /* ERTSOLV_CARDS_H */
