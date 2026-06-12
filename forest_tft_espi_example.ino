/*
 * forest_tft_espi_example.ino — TFT_eSPI wiring (comment-only reference)
 *
 * #include <TFT_eSPI.h>
 * #include "forest_tft.h"
 *
 * TFT_eSPI tft = TFT_eSPI();
 *
 * #undef FOR_DRAW_GLYPH
 * #define FOR_DRAW_GLYPH(tft, x, y, w, h, ch, fg, bg) \
 *   do { \
 *     (tft).fillRect(x, y, w, h, bg); \
 *     (tft).setTextColor(fg, bg); \
 *     (tft).setCursor(x, y); \
 *     (tft).print(ch); \
 *   } while (0)
 *
 * void setup() {
 *   tft.init();
 *   tft.setRotation(1);
 *   tft.fillScreen(FOR_SKY);
 *   forest_draw(&tft, 0, 0, 8, 8);
 * }
 *
 * void loop() {}
 */
