#pragma once

#include <stddef.h>
#include <stdint.h>

void kputc(char c);
void kputs(const char *s);
void kput_u64_dec(uint64_t v);
void kput_u64_hex(uint64_t v);
void kput_ptr(const void *p);

