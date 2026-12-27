#ifndef ERTSOLV_CONFIG_H
#define ERTSOLV_CONFIG_H

#include <gint/display.h>

/* fx-CG50 native VRAM resolution */
#define SCREEN_W        396
#define SCREEN_H        224

/* Layout geometry */
#define TOP_BAR_H        21
#define BOT_BAR_H        18
#define MENU_TOP         23
#define MENU_BOTTOM     203
#define MENU_H          (MENU_BOTTOM - MENU_TOP)
#define MENU_ROW_H       18
#define MENU_ROWS_VIS   (MENU_H / MENU_ROW_H) /* 10 rows */

#define EQ_TOP           24
#define EQ_BOTTOM        43
#define RES_BOTTOM      201

/* Limits */
#define MAX_VARS          3
#define MAX_INPUT_LEN    18
#define MAX_LINE_GLYPHS 256

/* Dark-mode RGB565 palette matching requested hex colors:
   BG #0B1020, Header #141D35, Gold #F5C542, Cyan #38BDF8, Text #F8FAFC */
#define COL_BG           C_RGB(1, 2, 4)     /* #0B1020 */
#define COL_BG_BAR       C_RGB(2, 3, 7)
#define COL_HDR_BG       C_RGB(3, 4, 8)     /* #141D35 */
#define COL_HDR_BORDER   C_RGB(7, 13, 22)
#define COL_GOLD         C_RGB(30, 24, 8)   /* #F5C542 */
#define COL_CYAN         C_RGB(7, 23, 31)   /* #38BDF8 */
#define COL_TEXT         C_RGB(31, 31, 31)  /* #F8FAFC */
#define COL_TEXT_DIM     C_RGB(17, 19, 24)
#define COL_SEL_GREEN    C_RGB(3, 12, 8)
#define COL_SEL_BORDER   C_RGB(6, 27, 15)
#define COL_EQ_BG        C_RGB(2, 5, 11)
#define COL_EQ_BORDER    C_RGB(7, 17, 26)
#define COL_EQ_TEXT      C_RGB(7, 23, 31)
#define COL_RES_BG       C_RGB(2, 11, 6)
#define COL_RES_BORDER   C_RGB(6, 28, 15)
#define COL_RES_TEXT     C_RGB(14, 31, 22)
#define COL_ERR_BG       C_RGB(12, 3, 3)
#define COL_ERR_BORDER   C_RGB(30, 10, 10)
#define COL_ERR_TEXT     C_RGB(31, 16, 16)
#define COL_INPUT_BG     C_RGB(2, 4, 8)
#define COL_INPUT_ACT    C_RGB(4, 9, 16)
#define COL_INPUT_BORDER C_RGB(8, 12, 19)
#define COL_INPUT_FOCUS  C_RGB(7, 23, 31)
#define COL_BORDER       C_RGB(8, 11, 18)
#define COL_CARD_BG      C_RGB(2, 4, 8)
#define COL_CARD_BORDER  C_RGB(6, 11, 18)

#endif /* ERTSOLV_CONFIG_H */
