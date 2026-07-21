#include "pmm.h"

#include "../print.h"

enum {
  PMM_MAX_PHYS = 1u << 30,  // 1 GiB (соответствует текущей identity-map в boot/boot.S)
};

static uint64_t g_bitmap[(PMM_MAX_PHYS / PMM_PAGE_SIZE) / 64];
static size_t g_free_pages;

static inline size_t frame_index(uintptr_t paddr) { return (size_t)(paddr / PMM_PAGE_SIZE); }

static inline void bit_set(size_t idx) { g_bitmap[idx / 64] |= (1ULL << (idx % 64)); }
static inline void bit_clr(size_t idx) { g_bitmap[idx / 64] &= ~(1ULL << (idx % 64)); }
static inline int bit_get(size_t idx) { return (g_bitmap[idx / 64] >> (idx % 64)) & 1ULL; }

static inline uintptr_t align_up(uintptr_t x, uintptr_t a) { return (x + (a - 1)) & ~(a - 1); }
static inline uintptr_t align_down(uintptr_t x, uintptr_t a) { return x & ~(a - 1); }

static void pmm_reserve_range(uintptr_t start, uintptr_t end) {
  if (end <= start) return;
  if (start >= PMM_MAX_PHYS) return;
  if (end > PMM_MAX_PHYS) end = PMM_MAX_PHYS;

  start = align_down(start, PMM_PAGE_SIZE);
  end = align_up(end, PMM_PAGE_SIZE);
  for (uintptr_t p = start; p < end; p += PMM_PAGE_SIZE) {
    size_t idx = frame_index(p);
    if (!bit_get(idx)) {
      bit_set(idx);
      if (g_free_pages) g_free_pages--;
    }
  }
}

static void pmm_free_range(uintptr_t start, uintptr_t end) {
  if (end <= start) return;
  if (start >= PMM_MAX_PHYS) return;
  if (end > PMM_MAX_PHYS) end = PMM_MAX_PHYS;

  start = align_up(start, PMM_PAGE_SIZE);
  end = align_down(end, PMM_PAGE_SIZE);
  for (uintptr_t p = start; p < end; p += PMM_PAGE_SIZE) {
    size_t idx = frame_index(p);
    if (bit_get(idx)) {
      bit_clr(idx);
      g_free_pages++;
    }
  }
}

void pmm_init(const mb2_info_t *mb2, uintptr_t kernel_start_phys, uintptr_t kernel_end_phys) {
  // Сначала считаем всё занятым.
  for (size_t i = 0; i < (sizeof(g_bitmap) / sizeof(g_bitmap[0])); i++) g_bitmap[i] = ~0ULL;
  g_free_pages = 0;

  const mb2_tag_mmap_t *mmap = mb2_find_mmap(mb2);

  if (!mmap) {
    // Без mmap не можем безопасно освобождать память.
    kputs("pmm: no multiboot2 mmap tag; PMM disabled\n");
    return;
  }

  const uint8_t *it = mmap->entries;
  const uint8_t *end = (const uint8_t *)mmap + mmap->tag.size;
  while (it + sizeof(mb2_mmap_entry_t) <= end) {
    const mb2_mmap_entry_t *e = (const mb2_mmap_entry_t *)(const void *)it;
    if (e->type == 1) {  // available
      uintptr_t start = (uintptr_t)e->base_addr;
      uintptr_t finish = (uintptr_t)(e->base_addr + e->length);
      pmm_free_range(start, finish);
    }
    it += mmap->entry_size;
  }

  // Никогда не отдаём самые низкие страницы: real-mode/BIOS/структуры загрузчика.
  pmm_reserve_range(0, 0x100000);

  // Зарезервировать ядро.
  pmm_reserve_range(kernel_start_phys, kernel_end_phys);

  // Зарезервировать сам mb2 info.
  if (mb2) pmm_reserve_range((uintptr_t)mb2, (uintptr_t)mb2 + mb2->total_size);

  kputs("pmm: free pages (<=1GiB): ");
  kput_u64_dec((uint64_t)g_free_pages);
  kputs("\n");
}

uintptr_t pmm_alloc_page(void) {
  size_t frames = (PMM_MAX_PHYS / PMM_PAGE_SIZE);
  for (size_t idx = 0; idx < frames; idx++) {
    if (!bit_get(idx)) {
      bit_set(idx);
      if (g_free_pages) g_free_pages--;
      return (uintptr_t)idx * PMM_PAGE_SIZE;
    }
  }
  return 0;
}

void pmm_free_page(uintptr_t paddr) {
  if ((paddr % PMM_PAGE_SIZE) != 0) return;
  if (paddr >= PMM_MAX_PHYS) return;
  size_t idx = frame_index(paddr);
  if (bit_get(idx)) {
    bit_clr(idx);
    g_free_pages++;
  }
}

size_t pmm_free_page_count(void) { return g_free_pages; }
