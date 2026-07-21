cmake_minimum_required(VERSION 3.20)

# Avoid CMake trying to link a host executable during compiler checks.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(myOS LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(myos_kernel
  kernel/libc.c
  kernel/print.c
  kernel/mb2.c
  kernel/mm/pmm.c
  kernel/mm/vmm.c
  kernel/mm/kheap.c
  arch/x86_64/vga.c
  arch/x86_64/serial.c
  boot/boot.S
  kernel/kernel.c
)

target_include_directories(myos_kernel PRIVATE
  arch/x86_64
  kernel
)

# freestanding x86_64 kernel (Multiboot2 + GRUB). GRUB enters 32-bit mode; boot/boot.S switches to long mode.
target_compile_options(myos_kernel PRIVATE
  -ffreestanding
  -fno-builtin
  -fno-stack-protector
  -fno-pic
  -fno-pie
  -fno-asynchronous-unwind-tables
  -fno-unwind-tables
  -Wall
  -Wextra
  -Wpedantic
  -Wno-unused-parameter
  -m64
  -mno-red-zone
  -mno-mmx
  -mno-sse
  -mno-sse2
)

target_link_options(myos_kernel PRIVATE
  -nostdlib
  -Wl,-T,${CMAKE_SOURCE_DIR}/linker/linker.ld
  -Wl,--build-id=none
  -Wl,--gc-sections
  -no-pie
  -m64
)

set_target_properties(myos_kernel PROPERTIES
  OUTPUT_NAME kernel
  SUFFIX .elf
)

find_program(GRUB_MKRESCUE grub-mkrescue)
if(GRUB_MKRESCUE)
  set(ISO_DIR     ${CMAKE_BINARY_DIR}/isodir)
  set(ISO_BOOT    ${ISO_DIR}/boot)
  set(ISO_GRUB    ${ISO_BOOT}/grub)
  set(ISO_OUTPUT  ${CMAKE_BINARY_DIR}/myos.iso)

  add_custom_command(
    OUTPUT ${ISO_OUTPUT}
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${ISO_DIR}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${ISO_GRUB}
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:myos_kernel> ${ISO_BOOT}/kernel.elf
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/iso/grub.cfg ${ISO_GRUB}/grub.cfg
    COMMAND ${GRUB_MKRESCUE} -o ${ISO_OUTPUT} ${ISO_DIR}
    DEPENDS myos_kernel ${CMAKE_SOURCE_DIR}/iso/grub.cfg
    VERBATIM
  )

  add_custom_target(iso DEPENDS ${ISO_OUTPUT})


  if(QEMU)
    add_custom_target(run
      COMMAND ${QEMU}
        -cdrom ${ISO_OUTPUT}
        -serial stdio
        -no-reboot
        -no-shutdown
      DEPENDS iso
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
      VERBATIM
    )
  endif()
  
  add_executable(run_qemu tools/run.c)

  add_dependencies(run_qemu iso)

  # чтобы запускался из build-директории (где лежит iso)
  set_target_properties(run_qemu PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
  )
else()
  message(STATUS "grub-mkrescue not found: target 'iso' will not be available")
endif()
