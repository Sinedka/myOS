.section .multiboot2
.align 8

# Multiboot2 header must be within the first 32 KiB of the kernel image.
multiboot2_header_start:
  .long 0xE85250D6          # magic
  .long 0                   # architecture (i386). GRUB enters 32-bit mode; we switch to long mode ourselves.
  .long multiboot2_header_end - multiboot2_header_start
  .long -(0xE85250D6 + 0 + (multiboot2_header_end - multiboot2_header_start))

  # end tag
  .short 0
  .short 0
  .long 8
multiboot2_header_end:

.section .text
.global _start
.type _start, @function

.code32
_start:
  cli

  mov %eax, mb2_magic
  mov %ebx, mb2_info

  lgdt gdt64_ptr

  mov $0x10, %ax               # data selector
  mov %ax, %ds
  mov %ax, %es
  mov %ax, %ss
  mov %ax, %fs
  mov %ax, %gs

  mov $stack_top32, %esp

  # Identity map the first 1 GiB using 2 MiB pages (enough for this tiny kernel + stacks).
  lea pd, %edi
  xor %ebx, %ebx
  mov $512, %ecx
.fill_pd:
  mov %ebx, %eax
  or $0x83, %eax                # present | writable | PS
  mov %eax, 0(%edi)             # low dword
  movl $0, 4(%edi)              # high dword (addr < 4 GiB)
  add $8, %edi
  add $0x200000, %ebx
  loop .fill_pd

  # Enable PAE.
  mov %cr4, %eax
  or $0x20, %eax                # CR4.PAE
  mov %eax, %cr4

  # Load page tables.
  mov $pml4, %eax
  mov %eax, %cr3

  # Enable long mode in EFER.
  mov $0xC0000080, %ecx         # IA32_EFER
  rdmsr
  or $0x00000100, %eax          # EFER.LME
  wrmsr

  # Enable paging.
  mov %cr0, %eax
  or $0x80000000, %eax          # CR0.PG
  mov %eax, %cr0

  # Far jump to load 64-bit code segment and enter long mode.
  ljmp $0x08, $long_mode_entry  # code selector

.code64
long_mode_entry:
  mov $stack_top64, %rsp
  xor %rbp, %rbp

  # System V AMD64 ABI: rdi=arg1, rsi=arg2
  mov mb2_magic(%rip), %edi
  mov mb2_info(%rip), %eax
  mov %rax, %rsi
  call kernel_main

.hang:
  hlt
  jmp .hang

.section .rodata
.align 8
gdt64:
  .quad 0x0000000000000000
  .quad 0x00AF9A000000FFFF      # 0x08: 64-bit code segment
  .quad 0x00AF92000000FFFF      # 0x10: data segment
gdt64_end:
gdt64_ptr:
  .word gdt64_end - gdt64 - 1
  .long gdt64

.section .data
.align 4096
pml4:
  .quad pdpt + 0x03             # present | writable (page tables are aligned, so + == |)
  .fill 511, 8, 0

.align 4096
pdpt:
  .quad pd + 0x03               # present | writable (page tables are aligned, so + == |)
  .fill 511, 8, 0

.align 4096
pd:
  .quad 0x0000000000000083      # 2 MiB page: present | writable | PS
  .fill 511, 8, 0

.section .bss
.align 4
mb2_magic:
  .long 0
mb2_info:
  .long 0

.align 16
stack_bottom:
  .skip 16384
stack_top64:

.align 16
stack_bottom32:
  .skip 4096
stack_top32:

.section .note.GNU-stack,"",@progbits
