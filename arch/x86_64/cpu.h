#pragma once

#include <stdint.h>

static inline uint64_t read_cr2(void) {
  uint64_t value;
  __asm__ __volatile__("mov %%cr2, %0" : "=r"(value));
  return value;
}

static inline uint64_t read_cr3(void) {
  uint64_t value;
  __asm__ __volatile__("mov %%cr3, %0" : "=r"(value));
  return value;
}

static inline void write_cr3(uint64_t value) {
  __asm__ __volatile__("mov %0, %%cr3" : : "r"(value) : "memory");
}

static inline void invlpg(void *addr) {
  __asm__ __volatile__("invlpg (%0)" : : "r"(addr) : "memory");
}

