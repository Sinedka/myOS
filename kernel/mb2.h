#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint32_t total_size;
  uint32_t reserved;
  uint8_t tags[];
} mb2_info_t;

typedef struct {
  uint32_t type;
  uint32_t size;
} mb2_tag_t;

enum {
  MB2_TAG_END = 0,
  MB2_TAG_CMDLINE = 1,
  MB2_TAG_BOOT_LOADER_NAME = 2,
  MB2_TAG_BASIC_MEMINFO = 4,
  MB2_TAG_MMAP = 6,
};

typedef struct {
  mb2_tag_t tag;
  uint32_t entry_size;
  uint32_t entry_version;
  uint8_t entries[];
} mb2_tag_mmap_t;

typedef struct {
  uint64_t base_addr;
  uint64_t length;
  uint32_t type;
  uint32_t reserved;
} mb2_mmap_entry_t;

const mb2_tag_t *mb2_first_tag(const mb2_info_t *info);
const mb2_tag_t *mb2_next_tag(const mb2_tag_t *tag);
const mb2_tag_mmap_t *mb2_find_mmap(const mb2_info_t *info);

