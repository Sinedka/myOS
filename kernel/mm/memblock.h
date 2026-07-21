#include <stdint.h>

typedef struct {
  uint64_t base;
  uint64_t size;
} memblock_region_t;

#define MAX_REGIONS 128

typedef struct {
  memblock_region_t regions[MAX_REGIONS];
  int cnt;
} memblock_type_t;

typedef struct {
  memblock_type_t memory;
  memblock_type_t reserved;
} memblock_t;

static memblock_t memblock;

static void memblock_add_region(memblock_type_t *type, uint64_t base,
                                uint64_t size) {
  if (type->cnt >= MAX_REGIONS)
    return;

  type->regions[type->cnt].base = base;
  type->regions[type->cnt].size = size;

  type->cnt++;
}

void memblock_add(uint64_t base, uint64_t size) {
  memblock_add_region(&memblock.memory, base, size);
}

void memblock_reserve(uint64_t base, uint64_t size) {
  memblock_add_region(&memblock.reserved, base, size);
}

static int intersects(uint64_t a_base, uint64_t a_size, uint64_t b_base,
                      uint64_t b_size) {
  uint64_t a_end = a_base + a_size;
  uint64_t b_end = b_base + b_size;

  return !(a_end <= b_base || b_end <= a_base);
}

static int memblock_is_reserved(uint64_t base, uint64_t size) {
  for (int i = 0; i < memblock.reserved.cnt; i++) {
    memblock_region_t *r = &memblock.reserved.regions[i];

    if (intersects(base, size, r->base, r->size)) {
      return 1;
    }
  }

  return 0;
}

static uint64_t align_up(uint64_t x, uint64_t align) {
  return (x + align - 1) & ~(align - 1);
}

void *memblock_alloc(uint64_t size, uint64_t align) {
  for (int i = 0; i < memblock.memory.cnt; i++) {
    memblock_region_t *r = &memblock.memory.regions[i];

    uint64_t start = align_up(r->base, align);

    uint64_t end = r->base + r->size;

    while (start + size <= end) {
      if (!memblock_is_reserved(start, size)) {
        memblock_reserve(start, size);

        return (void *)start;
      }

      start += align;
    }
  }

  return 0;
}

void memblock_init(void) {
  memblock.memory.cnt = 0;
  memblock.reserved.cnt = 0;
}
