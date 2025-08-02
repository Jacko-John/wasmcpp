#include "sections.h"

// 数据段编码格式如下：
// data_sec: 0x0B|byte_count|vec<data>
// data: data_mode | ...
//       0:u32 | offset_expr | vec<byte>            => active mode
//       1:u32 | vec<byte>                          => passive mode
//       2:u32 | mem_idx | offset_expr | vec<byte>  => active mode with memory
//       index

// 读取数据数量
void read_data_section(Module *m, const u8 *bytes, u32 *pos) {
  u32 mem_count = read_LEB128_unsigned(m, pos, 32);
  u32 mode, index, offset, size;
  // 依次对内存中每个部分进行初始化
  for (u32 s = 0; s < mem_count; s++) {
    // 读取数据模式 data_mode
    mode = read_LEB128_unsigned(m, pos, 32);
    switch (mode) {
    case 0:
      // 读取偏移量 offset_expr，并将计算结果设置为当前内存偏移量 offset
      run_init_expr(m, TYPE_I32, pos);
      offset = m->operand_stack[m->sp--].value.uint32;
      size = read_LEB128_unsigned(m, pos, 32);
      memcpy(m->memory.bytes + offset, bytes + *pos, size);
      *pos += size;
      break;
    case 1:
      // 读取初始化数据，并将其拷贝到当前内存中
      // TODO: 将数据解析出来并拷贝到相应的数组之中，下标从0开始按顺序递增
      FATAL("Passive mode for data segment unimplemented\n")
      break;
    case 2:
      // 读取内存索引 mem_idx（即初始化哪块内存）
      index = read_LEB128_unsigned(m, pos, 32);
      // 目前 Wasm 版本规定一个模块只能定义一块内存，所以 index 只能为 0
      // 读取偏移量 offset_expr，并将计算结果设置为当前内存偏移量 offset
      ASSERT(index == 0, "Only 1 default memory in MVP\n")
      run_init_expr(m, TYPE_I32, pos);
      offset = m->operand_stack[m->sp--].value.uint32;
      size = read_LEB128_unsigned(m, pos, 32);
      memcpy(m->memory.bytes + offset, bytes + *pos, size);
      *pos += size;
      break;
    default:
      FATAL("Unknown data mode %d\n", mode)
    }
  }
}