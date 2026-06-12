/*
 * sequoia_tree_tft.h
 * ASCII-art giant sequoia for small TFT colour displays (e.g. ILI9341,
 * ST7735, ST7789) driven by Adafruit_GFX or TFT_eSPI.
 *
 * The art is 29 columns x 29 rows. With the standard 6x8 built-in font
 * at textSize(1) it occupies 174 x 232 px, so it fits a 240x320 panel
 * in portrait with room to spare. Each row carries its own RGB565
 * colour so the canopy gets layered greens and the trunk gets the
 * characteristic cinnamon-red sequoia bark.
 *
 * Usage (Adafruit_GFX):
 *     #include "sequoia_tree_tft.h"
 *     drawSequoia(tft, 33, 44);   // x,y offset centres it on 240x320
 */

#ifndef SEQUOIA_TREE_TFT_H
#define SEQUOIA_TREE_TFT_H

#include <stdint.h>

#if defined(ARDUINO_ARCH_AVR)
  #include <avr/pgmspace.h>
#else
  #ifndef PROGMEM
    #define PROGMEM
  #endif
#endif

/* RGB565 palette */
#define SEQ_GREEN_LIGHT  0x4D08  /* tip / sunlit foliage  (72,160,64)  */
#define SEQ_GREEN_MID    0x2CC5  /* mid canopy            (44,152,40)  */
#define SEQ_GREEN_DARK   0x2364  /* shaded canopy         (32,108,32)  */
#define SEQ_BARK_RED     0x8A22  /* cinnamon bark         (139,69,19)  */
#define SEQ_BARK_DARK    0x6963  /* shadowed bark/roots   (104,44,28)  */
#define SEQ_GROUND       0x39E4  /* forest floor          (56,60,32)   */

#define SEQUOIA_ROWS 29
#define SEQUOIA_COLS 29

static const char sequoia_art[SEQUOIA_ROWS][SEQUOIA_COLS + 1] PROGMEM = {
  "             *               ",
  "            ^^^              ",
  "           ^^^^^             ",
  "          ^^^^^^^            ",
  "          \\^^^^^/            ",
  "         ^^^^^^^^^           ",
  "        ^^^^^^^^^^^          ",
  "        \\^^^^^^^^^/          ",
  "       ^^^^^^^^^^^^^         ",
  "      ^^^^^^^^^^^^^^^        ",
  "      \\^^^^^^^^^^^^^/        ",
  "     ^^^^^^^^^^^^^^^^^       ",
  "    ^^^^^^^^^^^^^^^^^^^      ",
  "    \\^^^^^^^^^^^^^^^^^/      ",
  "   ^^^^^^^^^^^^^^^^^^^^^     ",
  "  ^^^^^^^^^^^^^^^^^^^^^^^    ",
  "  \\^^^^^^^^^^^^^^^^^^^^^/    ",
  " ^^^^^^^^^^^^^^^^^^^^^^^^^   ",
  " \\^^^^^^^^^^^^^^^^^^^^^^^/   ",
  "  \\^^^^^^^^^^^^^^^^^^^^^/    ",
  "   \\^^^^^^^^^^^^^^^^^^^/     ",
  "          |||||||            ",
  "          |||||||            ",
  "          |||||||            ",
  "          |||||||            ",
  "         /|||||||\\           ",
  "        / ||||||| \\          ",
  "    ____/|||||||||\\____      ",
  "   ~~~~~~~~~~~~~~~~~~~~~     ",
};

/* One colour per row: layered greens down the crown, bark, then ground. */
static const uint16_t sequoia_colors[SEQUOIA_ROWS] PROGMEM = {
  SEQ_GREEN_LIGHT, SEQ_GREEN_LIGHT, SEQ_GREEN_LIGHT, SEQ_GREEN_MID,
  SEQ_GREEN_DARK,  SEQ_GREEN_MID,   SEQ_GREEN_MID,   SEQ_GREEN_DARK,
  SEQ_GREEN_MID,   SEQ_GREEN_MID,   SEQ_GREEN_DARK,  SEQ_GREEN_MID,
  SEQ_GREEN_MID,   SEQ_GREEN_DARK,  SEQ_GREEN_MID,   SEQ_GREEN_MID,
  SEQ_GREEN_DARK,  SEQ_GREEN_MID,   SEQ_GREEN_DARK,  SEQ_GREEN_DARK,
  SEQ_GREEN_DARK,
  SEQ_BARK_RED,    SEQ_BARK_RED,    SEQ_BARK_RED,    SEQ_BARK_RED,
  SEQ_BARK_RED,    SEQ_BARK_DARK,   SEQ_BARK_DARK,
  SEQ_GROUND,
};

/*
 * Draws the tree with the display's built-in 6x8 font.
 * Works with any Adafruit_GFX subclass or TFT_eSPI (same API surface).
 * Pass the top-left pixel position; textSize scales the whole tree.
 */
#ifdef ARDUINO
template <typename Display>
void drawSequoia(Display &tft, int16_t x, int16_t y, uint8_t textSize = 1) {
  tft.setTextSize(textSize);
  tft.setTextWrap(false);
  for (uint8_t row = 0; row < SEQUOIA_ROWS; row++) {
    tft.setTextColor((uint16_t)pgm_read_word(&sequoia_colors[row]));
    tft.setCursor(x, y + row * 8 * textSize);
    for (uint8_t col = 0; col < SEQUOIA_COLS; col++) {
      char c = (char)pgm_read_byte(&sequoia_art[row][col]);
      if (c == '\0') break;
      tft.write(c);
    }
  }
}
#endif /* ARDUINO */

#endif /* SEQUOIA_TREE_TFT_H */
