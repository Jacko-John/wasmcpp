#include "mem.h"
#include "module.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

int wasm_lock_memory(Module *module) {
  size_t size = module->memory.max_size * PAGE_SIZE;
  INFO("locking memory of size %ld\n", size)
  // 尝试保留地址空间（PROT_NONE + MAP_FIXED_NOREPLACE）
  void *result = mmap(NULL, size, PROT_NONE,
                      MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  if (result == MAP_FAILED)
    return -1;

  module->memory.bytes = result;
  return 0;
}

void wasm_init_memory_pool(MemoryPool *pool, Module *module) {
  // 锁定内存
  INFO("Locking memory\n")
  int ret = wasm_lock_memory(module);
  if (ret != 0)
    FATAL("Failed to lock memory")
  INFO("Memory locked\n")
  // 初始化第一个内存块
  INFO("Initializing first memory block\n")
  MemoryBlock *block = malloc(sizeof(MemoryBlock));
  block->used = block->size = module->memory.cur_size;
  // block->size = 1067;
  block->used = module->memory.cur_size;
  block->entry = module->memory.bytes;
  block->prev = NULL;
  block->next = NULL;
  u8 *res = mmap(block->entry, block->size * PAGE_SIZE, PROT_READ | PROT_WRITE,
                 MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, // 强制覆盖原有映射
                 -1, 0);
  if (res != block->entry)
    FATAL("Failed to map memory")
  INFO("Memory mapped\n")
  // 初始化内存池
  pool->block_cnt = 1;
  pool->tail = block;
  pool->hit_cnt = 0;
  pool->cur_size = module->memory.cur_size;
  // pool->cur_size = 1067;
  pool->max_size = module->memory.max_size;
  // 初始化内存分配器
  INFO("Initializing memory expander\n")
  pool->expander = malloc(sizeof(SmartExpander));
  init_expander(pool->expander, pool, 150, 1);
  INFO("Memory expander initialized\n")
}

u32 calculate_grow(MemoryPool *pool, u32 size, u32 *free_pages) {
  u32 free_pages_in_tail = pool->tail->size - pool->tail->used;
  if (free_pages != NULL)
    *free_pages = free_pages_in_tail;
  int request = free_pages_in_tail < size ? size - free_pages_in_tail : 0;
  return __calculate_grow(pool->expander, request);
}

void add_memory_block(MemoryPool *pool, MemoryBlock *block) {
  block->prev = pool->tail;
  block->next = NULL;
  pool->tail->next = block;
  pool->tail = block;
  pool->block_cnt++;
}

u32 wasm_grow_memory(MemoryPool *pool, Module *module, u32 size) {
  u32 free_pages = 0;
  u32 grow_size = calculate_grow(pool, size, &free_pages);
  // u32 grow_size = size;
  if (grow_size > 0) {
    DEBUG("growing memory by %d pages\n", grow_size);
    size -= free_pages;
    MemoryBlock *block = pool->tail;
    block->used = block->size;
    void *start_addr = (void *)block->entry + block->size * PAGE_SIZE;
    u8 *new_entry =
        mmap(start_addr, grow_size * PAGE_SIZE, PROT_READ | PROT_WRITE,
             MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, // 强制覆盖原有映射
             -1, 0);

    if (new_entry != start_addr)
      return -1;

    MemoryBlock *new_block = malloc(sizeof(MemoryBlock));
    new_block->size = grow_size;
    new_block->used = size;
    new_block->entry = new_entry;

    add_memory_block(pool, new_block);
    // new_block->prev = block;
    // new_block->next = block->next;
    // block->next = new_block;
    // pool->tail = new_block;
    // pool->block_cnt++;
    // TODO: allocate new pages and add them to the pool
  } else {
    pool->hit_cnt++;
    pool->tail->used += size;
  }
  pool->cur_size += grow_size;
  return 0;
}