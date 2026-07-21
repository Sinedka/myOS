#include "print.h"

#include "vga.h"
#include "serial.h"

static void kput_u64_hex_nibbles(uint64_t v, int nibbles) {
  for (int i = nibbles - 1; i >= 0; i--) {
    uint8_t x = (uint8_t)((v >> (i * 4)) & 0xFULL);
    char c = (x < 10) ? (char)('0' + x) : (char)('a' + (x - 10));
    kputc(c);
  }
}

void kputc(char c) {
  vga_putc(c);
  serial_putc(c == '\n' ? '\r' : c);
  if (c == '\n') serial_putc('\n');
}

void kputs(const char *s) {
  vga_write(s);
  serial_write(s);
}

void kput_u64_dec(uint64_t v) {
  char buf[32];
  size_t i = 0;
  if (v == 0) {
    kputc('0');
    return;
  }
  while (v > 0 && i < sizeof(buf)) {
    buf[i++] = (char)('0' + (v % 10));
    v /= 10;
  }
  while (i > 0) kputc(buf[--i]);
}

void kput_u64_hex(uint64_t v) {
  kputs("0x");
  kput_u64_hex_nibbles(v, 16);
}

void kput_ptr(const void *p) { kput_u64_hex((uint64_t)(uintptr_t)p); }
