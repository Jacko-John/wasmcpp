#ifndef WASM_MEM_H
#define WASM_MEM_H

#include "module.h"
#include <math.h>
#include <stdlib.h>
#include <sys/mman.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void init_expander(SmartExpander *expander, MemoryPool *pool,
                   int initial_factor, int base_growth);
void adjust_growth_factor(SmartExpander *expander, u32 proposed);

u32 __calculate_grow(SmartExpander *expander, u32 requested);

void wasm_init_memory_pool(MemoryPool *pool, Module *module);

u32 calculate_grow(MemoryPool *pool, u32 size, u32 *free_pages);

u32 wasm_grow_memory(MemoryPool *pool, Module *module, u32 size);

#endif /* WASM_MEM_H */