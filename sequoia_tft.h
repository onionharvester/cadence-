/*
 * sequoia_tft.h — ASCII sequoia tree for colour TFT displays
 *
 * Glyph grid: 42 × 30 at 8×8 px → 336 × 240 (320×240 TFT with 8 px overscan)
 * Adjust char_w / char_h in sequoia_draw() for other panels.
 *
 * Silhouette: small conical crown, massive furrowed trunk, Sierra mist,
 * flanking pines for scale, golden-hour sun.
 */

#ifndef SEQUOIA_TFT_H
#define SEQUOIA_TFT_H

#include <stdint.h>

/* ---- RGB565 palette (golden-hour Sierra) ---- */

#define SEQ_RGB565(r, g, b) \
  ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))

#define SEQ_SKY_DEEP    SEQ_RGB565( 18,  42,  92)
#define SEQ_SKY_MID     SEQ_RGB565( 46,  88, 148)
#define SEQ_SKY_HAZE    SEQ_RGB565(140, 176, 208)
#define SEQ_SUN         SEQ_RGB565(255, 196,  72)
#define SEQ_SUN_GLOW    SEQ_RGB565(255, 148,  48)
#define SEQ_STAR        SEQ_RGB565(255, 248, 210)
#define SEQ_MIST        SEQ_RGB565(188, 206, 220)
#define SEQ_RIDGE       SEQ_RGB565( 72,  88, 108)
#define SEQ_CANOPY_DK   SEQ_RGB565( 14,  52,  24)
#define SEQ_CANOPY      SEQ_RGB565( 28,  92,  38)
#define SEQ_CANOPY_LT   SEQ_RGB565( 62, 132,  50)
#define SEQ_NEEDLE_HI   SEQ_RGB565(108, 168,  62)
#define SEQ_TRUNK_DK    SEQ_RGB565( 52,  24,  12)
#define SEQ_TRUNK       SEQ_RGB565( 92,  44,  22)
#define SEQ_TRUNK_LT    SEQ_RGB565(142,  72,  36)
#define SEQ_BARK_FUR    SEQ_RGB565( 68,  34,  18)
#define SEQ_GROUND      SEQ_RGB565( 34,  48,  28)
#define SEQ_GROUND_LT   SEQ_RGB565( 54,  68,  36)
#define SEQ_GRASS       SEQ_RGB565( 48,  78,  34)

#define SEQ_COLS 42
#define SEQ_ROWS 30

/*
 * Symbol key:
 *   (space) sky       . haze         ~ mist
 *   o sun             * star         , distant ridge
 *   # @ & ^           canopy layers  / \ boughs
 *   |                 trunk edge     : ; ! bark furrows
 *   = -               soil           ' grass tuft
 */

static const char *const seq_art[SEQ_ROWS] = {
  /*  0 */ "                                    o*    ",
  /*  1 */ "                                          ",
  /*  2 */ "                 .              .         ",
  /*  3 */ "             .    ~       ~    .          ",
  /*  4 */ "          .       \\ | /       .           ",
  /*  5 */ "       .           \\|/           .        ",
  /*  6 */ "    ~   ~  ########^########  ~   ~       ",
  /*  7 */ "   ~     \\######################/    ~    ",
  /*  8 */ "        /##########|##########\\           ",
  /*  9 */ "       ~/######@@&&|&&@@######\\~          ",
  /* 10 */ "        /#####@@&&&|&&&@@#####\\           ",
  /* 11 */ "        |####@@&&&|&&&@@&&####|           ",
  /* 12 */ "         |###@@&&&|&&&@@&&###|            ",
  /* 13 */ "          |##@@&&&|&&&@@&&##|             ",
  /* 14 */ "   ^       |#@@&&&|&&&@@&&#|              ",
  /* 15 */ " /|\\        |@@&&&|&&&@@&&|         ^     ",
  /* 16 */ " /&\\         |@&&&|&&&@@&&|       /|\\     ",
  /* 17 */ "  |:;         |&&&|&&&@@&&|       /&\\     ",
  /* 18 */ "  |:;          |&&|&&&@@&&|        |:;    ",
  /* 19 */ " / \\            |&|&&&@@&&|        |:;    ",
  /* 20 */ "                 ||&&&@@&&|               ",
  /* 21 */ "                |:;;::!::;|               ",
  /* 22 */ "                |:;;::!::;|               ",
  /* 23 */ "                |:;;::!::;|               ",
  /* 24 */ "                |:;;::!::;|               ",
  /* 25 */ "                |:;;::!::;|               ",
  /* 26 */ "              /||:;;::!::;||\\             ",
  /* 27 */ "           / |:;;::!::;| \\               ",
  /* 28 */ "    '  ,,====|:;;::!::;|====,,  '         ",
  /* 29 */ "   ' =======|:;;::!::;|======= '          ",
};

/* ---- per-glyph colour lookup ---- */

static inline uint16_t seq_bg(char c) {
  switch (c) {
    case 'o':                                   return SEQ_SUN_GLOW;
    case '~': case '.':                         return SEQ_MIST;
    case ',':                                   return SEQ_SKY_MID;
    case '#': case '@': case '&': case '^':
    case '/': case '\\': case '|':             return SEQ_CANOPY_DK;
    case ':': case ';': case '!':              return SEQ_TRUNK_DK;
    case '=': case '-': case '\'':             return SEQ_GROUND;
    default:                                   return SEQ_SKY_DEEP;
  }
}

static inline uint16_t seq_fg(char c) {
  switch (c) {
    case 'o':                                   return SEQ_SUN;
    case '*':                                   return SEQ_STAR;
    case '.':                                   return SEQ_SKY_HAZE;
    case '~':                                   return SEQ_MIST;
    case ',':                                   return SEQ_RIDGE;
    case '\'':                                  return SEQ_GRASS;
    case '#':                                   return SEQ_CANOPY_DK;
    case '@':                                   return SEQ_CANOPY;
    case '&':                                   return SEQ_CANOPY_LT;
    case '^':                                   return SEQ_NEEDLE_HI;
    case '/': case '\\':                        return SEQ_CANOPY;
    case '|':                                   return SEQ_TRUNK;
    case ':':                                   return SEQ_TRUNK;
    case ';':                                   return SEQ_TRUNK_LT;
    case '!':                                   return SEQ_BARK_FUR;
    case '=':                                   return SEQ_GROUND;
    case '-':                                   return SEQ_GROUND_LT;
    case ' ':                                   return SEQ_SKY_MID;
    default:                                    return SEQ_SKY_MID;
  }
}

/* ---- renderer (override SEQ_DRAW_GLYPH for your stack) ---- */

#ifndef SEQ_DRAW_GLYPH
#define SEQ_DRAW_GLYPH(tft, x, y, w, h, ch, fg, bg) \
  do { (void)(tft); (void)(x); (void)(y); (void)(w); (void)(h); \
       (void)(ch); (void)(fg); (void)(bg); } while (0)
#endif

static inline void sequoia_draw(void *tft, int16_t x0, int16_t y0,
                                uint8_t char_w, uint8_t char_h) {
  for (uint8_t row = 0; row < SEQ_ROWS; row++) {
    const char *line = seq_art[row];
    for (uint8_t col = 0; col < SEQ_COLS; col++) {
      char c = line[col] ? line[col] : ' ';
      int16_t x = x0 + (int16_t)(col * char_w);
      int16_t y = y0 + (int16_t)(row * char_h);
      SEQ_DRAW_GLYPH(tft, x, y, char_w, char_h, c, seq_fg(c), seq_bg(c));
    }
  }
}

#endif /* SEQUOIA_TFT_H */
