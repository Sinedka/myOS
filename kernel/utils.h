#include <stdint.h>

static inline uint64_t roundup_pow_of_two(uint64_t n) {
  return 1ULL << (64 - __builtin_clzll(n - 1));
}

