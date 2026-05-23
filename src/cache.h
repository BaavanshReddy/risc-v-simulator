#ifndef CACHE_H
#define CACHE_H

#include <stdint.h>
#include <stdbool.h>
#include "memory.h"

#define CACHE_LINE_SIZE 64
#define CACHE_NUM_LINES 16
#define CACHE_SIZE (CACHE_LINE_SIZE * CACHE_NUM_LINES)  // 1 KiB

typedef struct {
    bool valid;
    uint32_t tag;
    uint8_t data[CACHE_LINE_SIZE];
} CacheLine;

typedef struct Cache {
    CacheLine lines[CACHE_NUM_LINES];
    uint64_t hits;
    uint64_t misses;
} Cache;

// Initialize cache
void cache_init(Cache *cache);

// Read a word from cache (write-through)
uint32_t cache_read_word(Cache *cache, Memory *mem, uint32_t addr);

// Write a word to cache (write-through)
void cache_write_word(Cache *cache, Memory *mem, uint32_t addr, uint32_t val);

// Print cache statistics
void cache_print_stats(Cache *cache);

#endif // CACHE_H
