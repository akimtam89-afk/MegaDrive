#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
#define ROM_CACHE_PAGE_SIZE 4096u
#define ROM_CACHE_PAGE_COUNT 4u
#define ROM_MANAGER_MAX_SIZE 0x800000u
int rom_manager_open(const char *path);
void rom_manager_close(void);
size_t rom_manager_size(void);
unsigned char rom_manager_read8(unsigned int address);
unsigned short rom_manager_read16(unsigned int address);
unsigned int rom_manager_read32(unsigned int address);
#ifdef __cplusplus
}
#endif
