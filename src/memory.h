#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include <stddef.h>

#define MEMORY_SIZE 65536  // 64 KiB

typedef struct Memory {
    uint8_t mem[MEMORY_SIZE];
} Memory;

// Initialize memory to zero
void mem_init(Memory *mem);

// Read/write operations
uint8_t mem_read_byte(Memory *mem, uint32_t addr);
uint16_t mem_read_half(Memory *mem, uint32_t addr);
uint32_t mem_read_word(Memory *mem, uint32_t addr);

void mem_write_byte(Memory *mem, uint32_t addr, uint8_t val);
void mem_write_half(Memory *mem, uint32_t addr, uint16_t val);
void mem_write_word(Memory *mem, uint32_t addr, uint32_t val);

// Load a program (array of uint32_t words) into memory at a given address
void mem_load_program(Memory *mem, uint32_t *program, size_t n_words, uint32_t addr);

#endif // MEMORY_H
