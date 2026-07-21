#include <stdint.h>

#include "vga.h"
#include "serial.h"

// Local includes (via target_include_directories: kernel/)
#include "mb2.h"
#include "mm/pmm.h"
#include "print.h"

extern char __kernel_start;
extern char __kernel_end;

// Multiboot2 bootloader jumps to _start with:
//   eax = 0x36d76289 (magic), ebx = multiboot2 info structure.
void kernel_main(uint32_t mb2_magic, void *mb2_info) {
  serial_init();
  vga_init(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
  kputs("myOS: hello world\n");

  if (mb2_magic != 0x36d76289u) {
    kputs("Warning: not booted via Multiboot2 (bad magic)\n");
  } else {
    kputs("Booted via GRUB (Multiboot2)\n");
  }

  const mb2_info_t *mb2 = (const mb2_info_t *)mb2_info;
  pmm_init(mb2, (uintptr_t)&__kernel_start, (uintptr_t)&__kernel_end);

  // Мини-тесты: PMM + heap.
  uintptr_t p = pmm_alloc_page();
  kputs("pmm: alloc page -> ");
  kput_u64_hex((uint64_t)p);
  kputs("\n");
  if (p) pmm_free_page(p);

  for (;;) {
    __asm__ __volatile__("hlt");
  }
}
