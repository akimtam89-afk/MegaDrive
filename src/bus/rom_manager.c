#include "rom_manager.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>
typedef struct { unsigned int page, age; int valid; unsigned char data[ROM_CACHE_PAGE_SIZE]; } rom_cache_entry_t;
static FILE *rom_file;
static size_t rom_length;
static unsigned int cache_clock;
static rom_cache_entry_t cache[ROM_CACHE_PAGE_COUNT];
static rom_cache_entry_t *get_page(unsigned int address)
{
    unsigned int page=address/ROM_CACHE_PAGE_SIZE;
    rom_cache_entry_t *victim=&cache[0];
    for(unsigned int i=0;i<ROM_CACHE_PAGE_COUNT;i++){
        if(cache[i].valid && cache[i].page==page){cache[i].age=++cache_clock;return &cache[i];}
        if(!cache[i].valid || cache[i].age<victim->age) victim=&cache[i];
    }
    memset(victim->data,0xFF,sizeof(victim->data)); victim->page=page; victim->age=++cache_clock; victim->valid=0;
    if(!rom_file)return victim;
    size_t offset=(size_t)page*ROM_CACHE_PAGE_SIZE;
    if(offset<rom_length && offset<=(size_t)LONG_MAX && fseek(rom_file,(long)offset,SEEK_SET)==0){
        size_t available=rom_length-offset; size_t count=available<ROM_CACHE_PAGE_SIZE?available:ROM_CACHE_PAGE_SIZE;
        if(fread(victim->data,1,count,rom_file)==count) victim->valid=1;
    }
    return victim;
}
int rom_manager_open(const char *path)
{
    rom_manager_close(); if(!path)return -1; rom_file=fopen(path,"rb"); if(!rom_file)return -1;
    if(fseek(rom_file,0,SEEK_END)!=0){rom_manager_close();return -1;}
    long length=ftell(rom_file);
    if(length<0 || (unsigned long)length>ROM_MANAGER_MAX_SIZE || fseek(rom_file,0,SEEK_SET)!=0){rom_manager_close();return -1;}
    rom_length=(size_t)length; cache_clock=0; memset(cache,0,sizeof(cache)); return 0;
}
void rom_manager_close(void){if(rom_file)fclose(rom_file);rom_file=NULL;rom_length=0;cache_clock=0;memset(cache,0,sizeof(cache));}
size_t rom_manager_size(void){return rom_length;}
unsigned char rom_manager_read8(unsigned int address){if(!rom_file||(size_t)address>=rom_length)return 0xFF;rom_cache_entry_t *e=get_page(address);return e->valid?e->data[address%ROM_CACHE_PAGE_SIZE]:0xFF;}
unsigned short rom_manager_read16(unsigned int address){return (unsigned short)(((unsigned int)rom_manager_read8(address)<<8)|rom_manager_read8(address+1u));}
unsigned int rom_manager_read32(unsigned int address){return ((unsigned int)rom_manager_read8(address)<<24)|((unsigned int)rom_manager_read8(address+1u)<<16)|((unsigned int)rom_manager_read8(address+2u)<<8)|rom_manager_read8(address+3u);}
