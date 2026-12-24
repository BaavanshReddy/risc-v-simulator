#include <inttypes.h>
#include "cache.h"
#include "memory.h"
#include <stdio.h>

void cache_init(Cache *cache) {
    for (int i = 0; i < CACHE_NUM_LINES; i++) {
        cache->lines[i].valid = false;
        cache->lines[i].tag = 0;
    }
    cache->hits = 0;
    cache->misses = 0;
}

// Address layout: [tag (upper bits) | index (4 bits) | offset (6 bits)]
// Total address width: 16 bits for 64KB
// Index: bits [9:6] selects one of 16 cache lines
// Tag: bits [15:10] identifies which memory block
// Offset: bits [5:0] within a 64-byte cache line

uint32_t cache_read_word(Cache *cache, Memory *mem, uint32_t addr) {
    uint32_t index = (addr >> 6) & 0xF;        // Bits [9:6]
    uint32_t tag = (addr >> 10) & 0xFFFF;      // Bits [25:10]
    uint32_t offset = addr & 0x3F;             // Bits [5:0]

    CacheLine *line = &cache->lines[index];

    if (line->valid && line->tag == tag) {
        // Cache hit
        cache->hits++;
        uint32_t val = (line->data[offset]) |
                       (line->data[offset + 1] << 8) |
                       (line->data[offset + 2] << 16) |
                       (line->data[offset + 3] << 24);
        return val;
    } else {
        // Cache miss
        cache->misses++;
        line->valid = true;
        line->tag = tag;

        // Load entire cache line from memory (64 bytes)
        uint32_t base_addr = addr & ~0x3F;
        for (int i = 0; i < CACHE_LINE_SIZE; i++) {
            line->data[i] = mem_read_byte(mem, base_addr + i);
        }

        uint32_t val = (line->data[offset]) |
                       (line->data[offset + 1] << 8) |
                       (line->data[offset + 2] << 16) |
                       (line->data[offset + 3] << 24);
        return val;
    }
}

void cache_write_word(Cache *cache, Memory *mem, uint32_t addr, uint32_t val) {
    // Write-through: always write to memory, and update cache if present
    mem_write_word(mem, addr, val);

    uint32_t index = (addr >> 6) & 0xF;
    uint32_t tag = (addr >> 10) & 0xFFFF;
    uint32_t offset = addr & 0x3F;

    CacheLine *line = &cache->lines[index];

    if (line->valid && line->tag == tag) {
        // Update cache line
        line->data[offset] = val & 0xFF;
        line->data[offset + 1] = (val >> 8) & 0xFF;
        line->data[offset + 2] = (val >> 16) & 0xFF;
        line->data[offset + 3] = (val >> 24) & 0xFF;
    }
}

void cache_print_stats(Cache *cache) {
    uint64_t total = cache->hits + cache->misses;
    double hit_rate = total > 0 ? (double)cache->hits / total * 100.0 : 0.0;
    printf("=== Cache Statistics ===\n");
    printf("Hits:      %" PRIu64 "\n", cache->hits);
    printf("Misses:    %" PRIu64 "\n", cache->misses);
    printf("Total:     %" PRIu64 "\n", total);
    printf("Hit Rate:  %.2f%%\n", hit_rate);
}
