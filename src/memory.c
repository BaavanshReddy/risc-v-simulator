#include "memory.h"
#include <string.h>

void mem_init(Memory *mem) {
    memset(mem->mem, 0, MEMORY_SIZE);
}

uint8_t mem_read_byte(Memory *mem, uint32_t addr) {
    if (addr >= MEMORY_SIZE) return 0;
    return mem->mem[addr];
}

uint16_t mem_read_half(Memory *mem, uint32_t addr) {
    if (addr + 1 >= MEMORY_SIZE) return 0;
    uint16_t val = mem->mem[addr] | (mem->mem[addr + 1] << 8);
    return val;
}

uint32_t mem_read_word(Memory *mem, uint32_t addr) {
    if (addr + 3 >= MEMORY_SIZE) return 0;
    uint32_t val = mem->mem[addr] |
                   (mem->mem[addr + 1] << 8) |
                   (mem->mem[addr + 2] << 16) |
                   (mem->mem[addr + 3] << 24);
    return val;
}

void mem_write_byte(Memory *mem, uint32_t addr, uint8_t val) {
    if (addr >= MEMORY_SIZE) return;
    mem->mem[addr] = val;
}

void mem_write_half(Memory *mem, uint32_t addr, uint16_t val) {
    if (addr + 1 >= MEMORY_SIZE) return;
    mem->mem[addr] = val & 0xFF;
    mem->mem[addr + 1] = (val >> 8) & 0xFF;
}

void mem_write_word(Memory *mem, uint32_t addr, uint32_t val) {
    if (addr + 3 >= MEMORY_SIZE) return;
    mem->mem[addr] = val & 0xFF;
    mem->mem[addr + 1] = (val >> 8) & 0xFF;
    mem->mem[addr + 2] = (val >> 16) & 0xFF;
    mem->mem[addr + 3] = (val >> 24) & 0xFF;
}

void mem_load_program(Memory *mem, uint32_t *program, size_t n_words, uint32_t addr) {
    for (size_t i = 0; i < n_words; i++) {
        mem_write_word(mem, addr + i * 4, program[i]);
    }
}
