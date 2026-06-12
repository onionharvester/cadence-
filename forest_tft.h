/*
 * forest_tft.h — simple forest scene with animals for colour TFT displays
 *
 * Glyph grid: 42 × 30 at 8×8 px → 336 × 240 (320×240 TFT)
 *
 *   tft.fillScreen(FOR_SKY);
 *   forest_draw(&tft, 0, 0, 8, 8);
 */

#ifndef FOREST_TFT_H
#define FOREST_TFT_H

#include <stdint.h>

#define FOR_RGB565(r, g, b) \
  ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))

#define FOR_SKY         FOR_RGB565( 80, 168, 228)
#define FOR_SKY_LT      FOR_RGB565(148, 204, 248)
#define FOR_CLOUD       FOR_RGB565(238, 244, 252)
#define FOR_SUN         FOR_RGB565(255, 210,  64)
#define FOR_TREE_DK     FOR_RGB565( 28,  72,  32)
#define FOR_TREE        FOR_RGB565( 48, 118,  52)
#define FOR_TREE_LT     FOR_RGB565( 88, 158,  72)
#define FOR_TRUNK       FOR_RGB565( 92,  58,  28)
#define FOR_TRUNK_DK    FOR_RGB565( 62,  38,  18)
#define FOR_BUSH        FOR_RGB565( 36,  92,  40)
#define FOR_WATER       FOR_RGB565( 52, 128, 198)
#define FOR_WATER_LT    FOR_RGB565( 96, 172, 228)
#define FOR_GROUND      FOR_RGB565( 58,  78,  38)
#define FOR_GROUND_DK   FOR_RGB565( 42,  58,  28)
#define FOR_GRASS       FOR_RGB565( 72, 118,  48)
#define FOR_BIRD        FOR_RGB565( 48,  88, 168)
#define FOR_RABBIT      FOR_RGB565(188, 178, 168)
#define FOR_RABBIT_DK   FOR_RGB565(128,  98,  72)
#define FOR_DEER        FOR_RGB565(168, 118,  72)
#define FOR_DEER_DK     FOR_RGB565(118,  78,  48)
#define FOR_FOX         FOR_RGB565(228, 108,  48)
#define FOR_SQUIRREL    FOR_RGB565(142,  88,  48)

#define FOR_COLS 42
#define FOR_ROWS 30

/*
 *   o sun        . cloud       > B < bird
 *   ^ / \ | #   trees         @ bushes       S squirrel
 *   w ( n ) "   rabbit         Y [d] l  deer   u - f fox
 *   ~ stream     = ' " ground
 */

static const char *const forest_art[FOR_ROWS] = {
  /*  0 */ "                                    o     ",
  /*  1 */ "                                          ",
  /*  2 */ "                 > B <                    ",
  /*  3 */ "              .           .               ",
  /*  4 */ "                                          ",
  /*  5 */ "        ^           ^           ^         ",
  /*  6 */ "       /|\\         /|\\         /|\\        ",
  /*  7 */ "        |#|    S    |#|         |#|       ",
  /*  8 */ "        |#|         |#|         |#|       ",
  /*  9 */ "        |#|         |#|         |#|       ",
  /* 10 */ "        |#|         |#|         |#|       ",
  /* 11 */ "        |#|         |#|         |#|       ",
  /* 12 */ "        |#|         |#|         |#|       ",
  /* 13 */ "        |#|         |#|         |#|       ",
  /* 14 */ "                                          ",
  /* 15 */ "   @@@         @@@         @@@            ",
  /* 16 */ "                                          ",
  /* 17 */ "                                          ",
  /* 18 */ "                                          ",
  /* 19 */ "                                          ",
  /* 20 */ "                  Y                       ",
  /* 21 */ "    ww           [d]           u-u        ",
  /* 22 */ "   (n)            l l          (f )       ",
  /* 23 */ "     \"                                    ",
  /* 24 */ "        ~~~~~~~~~~~~~~~~                  ",
  /* 25 */ "                                          ",
  /* 26 */ " '' ================================== '' ",
  /* 27 */ "==========================================",
  /* 28 */ "==========================================",
  /* 29 */ "                                          ",
};

static inline uint16_t forest_bg(char c) {
  switch (c) {
    case 'o':                                   return FOR_SUN;
    case '.':                                   return FOR_SKY_LT;
    case '>': case '<': case 'B':              return FOR_SKY;
    case '^': case '/': case '\\': case '@':   return FOR_TREE_DK;
    case '#':                                   return FOR_TRUNK_DK;
    case '|':                                   return FOR_TRUNK;
    case '~':                                   return FOR_WATER_LT;
    case '=': case '\'':                        return FOR_GROUND;
    case '"':                                   return FOR_GROUND;
    default:                                    return FOR_SKY;
  }
}

static inline uint16_t forest_fg_at(char c, uint8_t row, uint8_t col) {
  if (c == '(' || c == ')') {
    if (row == 22 && col >= 30)
      return FOR_FOX;
    return FOR_RABBIT;
  }
  switch (c) {
    case 'o':                                   return FOR_SUN;
    case '.':                                   return FOR_CLOUD;
    case '>': case '<': case 'B':              return FOR_BIRD;
    case '^':                                   return FOR_TREE_LT;
    case '/': case '\\':                        return FOR_TREE;
    case '#':                                   return FOR_TRUNK;
    case '|':                                   return FOR_TRUNK_DK;
    case '@':                                   return FOR_BUSH;
    case 'S':                                   return FOR_SQUIRREL;
    case 'w': case '"':                         return FOR_RABBIT;
    case 'n':                                   return FOR_RABBIT_DK;
    case 'Y': case 'l': case '[': case ']':    return FOR_DEER;
    case 'd':                                   return FOR_DEER_DK;
    case 'u': case 'f':                         return FOR_FOX;
    case '-':                                   return (row == 21 && col >= 30) ? FOR_FOX : FOR_SKY_LT;
    case '~':                                   return FOR_WATER;
    case '=':                                   return FOR_GROUND_DK;
    case '\'':                                  return FOR_GRASS;
    case ' ':                                   return FOR_SKY_LT;
    default:                                    return FOR_SKY_LT;
  }
}

#ifndef FOR_DRAW_GLYPH
#define FOR_DRAW_GLYPH(tft, x, y, w, h, ch, fg, bg) \
  do { (void)(tft); (void)(x); (void)(y); (void)(w); (void)(h); \
       (void)(ch); (void)(fg); (void)(bg); } while (0)
#endif

static inline void forest_draw(void *tft, int16_t x0, int16_t y0,
                               uint8_t char_w, uint8_t char_h) {
  for (uint8_t row = 0; row < FOR_ROWS; row++) {
    const char *line = forest_art[row];
    for (uint8_t col = 0; col < FOR_COLS; col++) {
      char c = line[col] ? line[col] : ' ';
      int16_t x = x0 + (int16_t)(col * char_w);
      int16_t y = y0 + (int16_t)(row * char_h);
      FOR_DRAW_GLYPH(tft, x, y, char_w, char_h, c,
                     forest_fg_at(c, row, col), forest_bg(c));
    }
  }
}

#endif /* FOREST_TFT_H */
