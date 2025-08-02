#include "sections.h"

// 解析元素段
// 元素段用于存放表初始化数据
// 元素项包含三部分：1.表索引（初始化哪张表）2.表内偏移量（从哪开始初始化）3.
// 函数索引列表（给定的初始化数据）

// 元素段编码格式如下：
// elem_sec: 0x09|byte_count|vec<elem>
// elem:
//        0|expr|vec<func_idx>                       => active mode in table 0
//        1|elem_kind|vec<func_idx>                  => passive mode
//        2|table_idx|expr|elem_kind|vec<func_idx>   => active mode with table
//        index 3|elem_kind|vec<func_idx>                  => declarative mode
//        4|expr|vec<expr>                           => active mode in table 0
//        5|ref_type|vec<expr>                       => passive mode
//        6|table_idx|expr|ref_type|vec<expr>        => active mode with table
//        index 7|ref_type|vec<expr>                       => declarative mode
// elem_kind: 0x00 => funcref

void read_element_section(Module *m, const u8 *bytes, u32 *pos) {
  u32 elem_count = read_LEB128_unsigned(m, pos, 32);

  u32 offset, num_elem, table_idx;
  u8 elem_kind, ref_type;
  Table *table;
  // 依次对表中每个元素进行初始化
  for (u32 c = 0; c < elem_count; c++) {
    // 读取元素项的类型
    u32 elem_type = read_LEB128_unsigned(m, pos, 32);
    switch (elem_type) {
    case 0:
      run_init_expr(m, TYPE_I32, pos);
      offset = m->operand_stack[m->sp--].value.uint32;
      table = &m->tables[0];
      num_elem = read_LEB128_unsigned(m, pos, 32);
      for (u32 i = 0; i < num_elem; i++) {
        table->entries[offset + i] = read_LEB128_unsigned(m, pos, 32);
      }
      break;
    case 2:
      table_idx = read_LEB128_unsigned(m, pos, 32);
      run_init_expr(m, TYPE_I32, pos);
      offset = m->operand_stack[m->sp--].value.uint32;
      elem_kind = read_LEB128_unsigned(m, pos, 7); // elem_kind
      table = &m->tables[table_idx];
      num_elem = read_LEB128_unsigned(m, pos, 32);
      for (u32 i = 0; i < num_elem; i++) {
        table->entries[offset + i] = read_LEB128_unsigned(m, pos, 32);
      }
      break;
    case 4:
      run_init_expr(m, TYPE_I32, pos);
      offset = m->operand_stack[m->sp--].value.uint32;
      num_elem = read_LEB128_unsigned(m, pos, 32);
      for (u32 i = 0; i < num_elem; i++) {
        run_init_expr(m, TYPE_I32, pos);
        table->entries[offset + i] = m->operand_stack[m->sp--].value.uint32;
      }
      break;
    case 6:
      table_idx = read_LEB128_unsigned(m, pos, 32);
      run_init_expr(m, TYPE_I32, pos);
      offset = m->operand_stack[m->sp--].value.uint32;
      ref_type = read_LEB128_unsigned(m, pos, 7); //
      num_elem = read_LEB128_unsigned(m, pos, 32);
      for (u32 i = 0; i < num_elem; i++) {
        run_init_expr(m, TYPE_I32, pos);
        table->entries[offset + i] = m->operand_stack[m->sp--].value.uint32;
      }
      break;
    default:
      FATAL("Unsupported elem type %d\n", elem_type)
    }
  }
}