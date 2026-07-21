#include "serial.h"

#include <stddef.h>
#include <stdint.h>

#include "io.h"

enum {
  COM1 = 0x3F8,
};

static int serial_tx_ready(void) { return (inb(COM1 + 5) & 0x20) != 0; }

void serial_init(void) {
  outb(COM1 + 1, 0x00);  // disable interrupts
  outb(COM1 + 3, 0x80);  // enable DLAB
  outb(COM1 + 0, 0x03);  // divisor low (38400 baud if base 115200)
  outb(COM1 + 1, 0x00);  // divisor high
  outb(COM1 + 3, 0x03);  // 8 bits, no parity, one stop bit
  outb(COM1 + 2, 0xC7);  // enable FIFO, clear, 14-byte threshold
  outb(COM1 + 4, 0x0B);  // IRQs enabled, RTS/DSR set
}

void serial_putc(char c) {
  while (!serial_tx_ready()) {
  }
  outb(COM1, (uint8_t)c);
}

void serial_write(const char *s) {
  if (!s) return;
  for (size_t i = 0; s[i] != '\0'; i++) {
    if (s[i] == '\n') serial_putc('\r');
    serial_putc(s[i]);
  }
}
