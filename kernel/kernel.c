#include <stdint.h>

#include "vga.h"

// Multiboot2 bootloader jumps to _start with:
//   eax = 0x36d76289 (magic), ebx = multiboot2 info structure.
void kernel_main(uint32_t mb2_magic, void *mb2_info) {
  (void)mb2_info;

  vga_init(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
  vga_write("myOS: hello world\n");

  if (mb2_magic != 0x36d76289u) {
    vga_write("Warning: not booted via Multiboot2 (bad magic)\n");
  } else {
    vga_write("Booted via GRUB (Multiboot2)\n");
  }

  for (;;) {
    __asm__ __volatile__("hlt");
  }
}

