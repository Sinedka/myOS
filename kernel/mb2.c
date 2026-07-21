#include "mb2.h"

static inline uintptr_t align_up_uintptr(uintptr_t x, uintptr_t a) {
  return (x + (a - 1)) & ~(a - 1);
}

const mb2_tag_t *mb2_first_tag(const mb2_info_t *info) {
  if (!info) return (const mb2_tag_t *)0;
  return (const mb2_tag_t *)(const void *)info->tags;
}

const mb2_tag_t *mb2_next_tag(const mb2_tag_t *tag) {
  if (!tag) return (const mb2_tag_t *)0;
  uintptr_t next = (uintptr_t)tag + tag->size;
  next = align_up_uintptr(next, 8);
  return (const mb2_tag_t *)(const void *)next;
}

const mb2_tag_mmap_t *mb2_find_mmap(const mb2_info_t *info) {
  for (const mb2_tag_t *tag = mb2_first_tag(info); tag; tag = mb2_next_tag(tag)) {
    if (tag->type == MB2_TAG_END) return (const mb2_tag_mmap_t *)0;
    if (tag->type == MB2_TAG_MMAP) return (const mb2_tag_mmap_t *)(const void *)tag;
  }
  return (const mb2_tag_mmap_t *)0;
}

