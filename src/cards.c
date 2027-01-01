#include "cards.h"

extern const bopti_image_t img_e01_ch1_astro1;
extern const bopti_image_t img_e02_ch1_astro2;
extern const bopti_image_t img_e03_ch1_galaxies;
extern const bopti_image_t img_e04_ch1_stages1;
extern const bopti_image_t img_e05_ch1_stages2;
extern const bopti_image_t img_e06_ch2_kepler;
extern const bopti_image_t img_e07_ch2_orbits;
extern const bopti_image_t img_e08_ch3_minerals;
extern const bopti_image_t img_e09_ch4_rocks1;
extern const bopti_image_t img_e10_ch4_rocks2;
extern const bopti_image_t img_e11_ch4_rocks3;
extern const bopti_image_t img_e12_ch5_plates1;
extern const bopti_image_t img_e13_ch5_plates2;
extern const bopti_image_t img_e14_ch6_volcanoes;
extern const bopti_image_t img_e15_ch6_waves;
extern const bopti_image_t img_e16_ch6_scales;

static const ErtCard g_ert_cards[ERT_CARD_COUNT] = {
    { "1/16",  &img_e01_ch1_astro1 },
    { "2/16",  &img_e02_ch1_astro2 },
    { "3/16",  &img_e03_ch1_galaxies },
    { "4/16",  &img_e04_ch1_stages1 },
    { "5/16",  &img_e05_ch1_stages2 },
    { "6/16",  &img_e06_ch2_kepler },
    { "7/16",  &img_e07_ch2_orbits },
    { "8/16",  &img_e08_ch3_minerals },
    { "9/16",  &img_e09_ch4_rocks1 },
    { "10/16", &img_e10_ch4_rocks2 },
    { "11/16", &img_e11_ch4_rocks3 },
    { "12/16", &img_e12_ch5_plates1 },
    { "13/16", &img_e13_ch5_plates2 },
    { "14/16", &img_e14_ch6_volcanoes },
    { "15/16", &img_e15_ch6_waves },
    { "16/16", &img_e16_ch6_scales }
};

const ErtCard *ert_cards_get(int idx)
{
    if (idx < 0 || idx >= ERT_CARD_COUNT) return &g_ert_cards[0];
    return &g_ert_cards[idx];
}
