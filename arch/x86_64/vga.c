#include "vga.h"

enum { VGA_WIDTH = 80, VGA_HEIGHT = 25 };

static volatile uint16_t *const g_vga = (volatile uint16_t *)0xB8000;
static uint8_t g_color;
static size_t g_row;
static size_t g_col;

static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
  return (uint8_t)(fg | (bg << 4));
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
  return (uint16_t)uc | ((uint16_t)color << 8);
}

void vga_init(vga_color_t fg, vga_color_t bg) {
  g_color = vga_entry_color(fg, bg);
  g_row = 0;
  g_col = 0;
  vga_clear();
}

void vga_clear(void) {
  for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      g_vga[y * VGA_WIDTH + x] = vga_entry(' ', g_color);
    }
  }
  g_row = 0;
  g_col = 0;
}

static void vga_newline(void) {
  g_col = 0;
  if (g_row + 1 < VGA_HEIGHT) {
    g_row++;
    return;
  }

  // Simple scroll: move lines up by one.
  for (size_t y = 1; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      g_vga[(y - 1) * VGA_WIDTH + x] = g_vga[y * VGA_WIDTH + x];
    }
  }
  for (size_t x = 0; x < VGA_WIDTH; x++) {
    g_vga[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', g_color);
  }
}

void vga_putc(char c) {
  if (c == '\n') {
    vga_newline();
    return;
  }

  g_vga[g_row * VGA_WIDTH + g_col] = vga_entry((unsigned char)c, g_color);
  g_col++;
  if (g_col >= VGA_WIDTH) {
    vga_newline();
  }
}

void vga_write(const char *s) {
  if (!s) return;
  for (size_t i = 0; s[i] != '\0'; i++) {
    vga_putc(s[i]);
  }
}

