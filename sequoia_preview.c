/*
 * sequoia_preview.c — host preview for sequoia_tft.h
 *
 *   gcc -O2 -o sequoia_preview sequoia_preview.c && ./sequoia_preview
 */

#include <stdio.h>
#include "sequoia_tft.h"

static void print_plain(void) {
  for (uint8_t row = 0; row < SEQ_ROWS; row++)
    puts(seq_art[row]);
}

static const char *ansi_fg(uint16_t c) {
  uint8_t r = (c >> 11) << 3;
  uint8_t g = ((c >> 5) & 0x3F) << 2;
  uint8_t b = (c & 0x1F) << 3;
  static char buf[24];
  snprintf(buf, sizeof buf, "\033[38;2;%u;%u;%um", r, g, b);
  return buf;
}

static const char *ansi_bg(uint16_t c) {
  uint8_t r = (c >> 11) << 3;
  uint8_t g = ((c >> 5) & 0x3F) << 2;
  uint8_t b = (c & 0x1F) << 3;
  static char buf[24];
  snprintf(buf, sizeof buf, "\033[48;2;%u;%u;%um", r, g, b);
  return buf;
}

static void print_colour(void) {
  for (uint8_t row = 0; row < SEQ_ROWS; row++) {
    const char *line = seq_art[row];
    for (uint8_t col = 0; col < SEQ_COLS; col++) {
      char c = line[col] ? line[col] : ' ';
      uint16_t fg = seq_fg(c);
      uint16_t bg = seq_bg(c);
      char out = (c == ' ') ? ' ' : c;
      printf("%s%s%c", ansi_bg(bg), ansi_fg(fg), out);
    }
    puts("\033[0m");
  }
}

int main(void) {
  puts("--- plain ---");
  print_plain();
  puts("--- colour (RGB ANSI) ---");
  print_colour();
  return 0;
}
