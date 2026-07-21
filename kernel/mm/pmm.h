#pragma once

#include <stddef.h>
#include <stdint.h>

#include "../mb2.h"

enum { PMM_PAGE_SIZE = 4096 };

void pmm_init(const mb2_info_t *mb2, uintptr_t kernel_start_phys, uintptr_t kernel_end_phys);

uintptr_t pmm_alloc_page(void);

void pmm_free_page(uintptr_t paddr);

size_t pmm_free_page_count(void);

