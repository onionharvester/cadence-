/*
 * sequoia_tft.h — ASCII sequoia tree for colour TFT displays
 *
 * Glyph grid: 42 × 30 characters at 8×8 px → 336 × 240 (fits 320×240 TFT)
 * Scale char_w/char_h in the draw call for other panel sizes.
 *
 * Example (TFT_eSPI):
 *   tft.fillScreen(SEQ_SKY_DEEP);
 *   sequoia_draw_tft(tft, 0, 0, 8, 8);
 */

#ifndef SEQUOIA_TFT_H
#define SEQUOIA_TFT_H

#include <stdint.h>

/* ---- RGB565 palette ---- */

#define SEQ_RGB565(r, g, b) \
  ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))

#define SEQ_SKY_DEEP    SEQ_RGB565( 26,  58, 118)
#define SEQ_SKY_MID     SEQ_RGB565( 52, 104, 168)
#define SEQ_SKY_HAZE    SEQ_RGB565(148, 184, 212)
#define SEQ_STAR        SEQ_RGB565(255, 248, 200)
#define SEQ_MIST        SEQ_RGB565(196, 212, 224)
#define SEQ_CANOPY_DK   SEQ_RGB565( 18,  58,  28)
#define SEQ_CANOPY      SEQ_RGB565( 34, 100,  46)
#define SEQ_CANOPY_LT   SEQ_RGB565( 72, 148,  58)
#define SEQ_NEEDLE_HI   SEQ_RGB565(118, 178,  72)
#define SEQ_TRUNK_DK    SEQ_RGB565( 58,  28,  16)
#define SEQ_TRUNK       SEQ_RGB565( 96,  48,  28)
#define SEQ_TRUNK_LT    SEQ_RGB565(148,  78,  42)
#define SEQ_BARK_FUR    SEQ_RGB565( 72,  38,  22)
#define SEQ_GROUND      SEQ_RGB565( 38,  52,  32)
#define SEQ_GROUND_LT   SEQ_RGB565( 58,  72,  42)

#define SEQ_COLS 42
#define SEQ_ROWS 30

/* ---- ASCII art ---- */
/*
 * Symbol key (see seq_fg / seq_bg for colours):
 *   (space) sky          . haze speck       * star
 *   ~ mist               # dark canopy      @ mid canopy
 *   & light canopy       ^ crown tip        / \ boughs
 *   | trunk edge         : ; bark grain     ! deep furrow
 *   = - ground           ` root shadow
 */

static const char *const seq_art[SEQ_ROWS] = {
  /*  0 */ "                                         *",
  /*  1 */ "                    .                 .   ",
  /*  2 */ "                 .      \\       /      .  ",
  /*  3 */ "              .         \\  |  /         . ",
  /*  4 */ "           .             \\|/              ",
  /*  5 */ "        ~   ~    ########^#######    ~   ~",
  /*  6 */ "     ~    \\########################/    ~ ",
  /*  7 */ "   ~     /##########|##########\\      ~   ",
  /*  8 */ "  ~    ~/######@@&&&|&&&@@######\\~     ~  ",
  /*  9 */ " ~    ~/#####@@&&&|&&&@@&#####\\~      ~   ",
  /* 10 */ " ~   ~/#####@@&&|&&&@@&&#####\\~       ~   ",
  /* 11 */ "     |####@@&&|&&&@@&&####|               ",
  /* 12 */ "     |###@@&&|&&&@@&&###|                 ",
  /* 13 */ "     |##@@&&|&&&@@&&##|                   ",
  /* 14 */ "     |#@@&&|&&&@@&&#|                     ",
  /* 15 */ "     |@@&&|&&&@@&&|                       ",
  /* 16 */ "     |@&&|&&&@@&&|                        ",
  /* 17 */ "     |&&|&&&@@&&|                         ",
  /* 18 */ "     |&|&&&@@&&|                          ",
  /* 19 */ "     ||&&&@@&&|                           ",
  /* 20 */ "     ||:;;::!::;|                         ",
  /* 21 */ "     ||:;;::!::;|                         ",
  /* 22 */ "     ||:;;::!::;|                         ",
  /* 23 */ "     ||:;;::!::;|                         ",
  /* 24 */ "     ||:;;::!::;|                         ",
  /* 25 */ "     ||:;;::!::;|                         ",
  /* 26 */ "     ||:;;::!::;|                         ",
  /* 27 */ "    /||:;;::!::;||\\                       ",
  /* 28 */ "   / ||:;;::!::;|| \\                      ",
  /* 29 */ " ====||:;;::!::;||====                    ",
};

/* ---- per-glyph colour lookup ---- */

static inline uint16_t seq_bg(char c) {
  switch (c) {
    case '~': case '.': case '`': return SEQ_MIST;
    case '#': case '@': case '&': case '^':
    case '/': case '\\': case '|':            return SEQ_CANOPY_DK;
    case ':': case ';': case '!':             return SEQ_TRUNK_DK;
    case '=': case '-':                       return SEQ_GROUND;
    default:                                  return SEQ_SKY_DEEP;
  }
}

static inline uint16_t seq_fg(char c) {
  switch (c) {
    case '*':                                   return SEQ_STAR;
    case '.':                                   return SEQ_SKY_HAZE;
    case '~':                                   return SEQ_MIST;
    case '`':                                   return SEQ_GROUND;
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
