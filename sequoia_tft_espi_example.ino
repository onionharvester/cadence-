/*
 * sequoia_tft_espi_example.ino — drop-in TFT_eSPI wiring (comment-only reference)
 *
 * #include <TFT_eSPI.h>
 * #include "sequoia_tft.h"
 *
 * TFT_eSPI tft = TFT_eSPI();
 *
 * #undef SEQ_DRAW_GLYPH
 * #define SEQ_DRAW_GLYPH(tft, x, y, w, h, ch, fg, bg) \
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
 *   tft.fillScreen(SEQ_SKY_DEEP);
 *   sequoia_draw(&tft, 0, 0, 8, 8);   // 336×240 on a 320×240 panel
 * }
 *
 * void loop() {}
 */
