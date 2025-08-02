#include "interpreter.h"
#include "mem.h"
#include "module.h"
#include "utils.h"
#include <stdio.h>

void memLoad(Module *m, u8 opcode, Value *stack, u8 *maddr) {
  switch (opcode) {
  case I32Load:
    // 从内存拷贝 4 个字节数到操作数栈顶（栈顶类型为 32 位整数）
    memcpy(&stack[m->sp].value, maddr, 4);
    stack[m->sp].type = TYPE_I32;
    break;

  case I64Load:
    // 从内存拷贝 8 个字节数到操作数栈顶（栈顶类型为 64 位整数）
    memcpy(&stack[m->sp].value, maddr, 8);
    stack[m->sp].type = TYPE_I64;
    break;
  case F32Load:
    // 从内存拷贝 4 个字节数到操作数栈顶（栈顶类型为 32 位浮点数）
    memcpy(&stack[m->sp].value, maddr, 4);
    stack[m->sp].type = TYPE_F32;
    break;
  case F64Load:
    // 从内存拷贝 8 个字节数到操作数栈顶（栈顶类型为 64 位浮点数）
    memcpy(&stack[m->sp].value, maddr, 8);
    stack[m->sp].type = TYPE_F64;
    break;
  case I32Load8S:
    // 从内存拷贝 1 个字节有符号数到操作数栈顶（栈顶类型为 32 位整数）
    memcpy(&stack[m->sp].value, maddr, 1);
    sext_8_32(&stack[m->sp].value.uint32);
    stack[m->sp].type = TYPE_I32;
    break;
  case I32Load8U:
    // 从内存拷贝 1 个字节无符号数到操作数栈顶（栈顶类型为 32 位整数）
    // 因为是无符号数，在转换为更大的数据类型时，只需简单地在开头添加 0
    // 占位，无需特殊转换
    memcpy(&stack[m->sp].value, maddr, 1);
    stack[m->sp].type = TYPE_I32;
    break;
  case I32Load16S:
    // 从内存拷贝 2 个字节有符号数到操作数栈顶（栈顶类型为 32 位整数）
    memcpy(&stack[m->sp].value, maddr, 2);
    sext_16_32(&stack[m->sp].value.uint32);
    stack[m->sp].type = TYPE_I32;
    break;
  case I32Load16U:
    // 从内存拷贝 2 个字节无符号数到操作数栈顶（栈顶类型为 32 位整数）
    // 因为是无符号数，在转换为更大的数据类型时，只需简单地在开头添加 0
    // 占位，无需特殊转换
    memcpy(&stack[m->sp].value, maddr, 2);
    stack[m->sp].type = TYPE_I32;
    break;
  case I64Load8S:
    // 从内存拷贝 1 个字节有符号数到操作数栈顶（栈顶类型为 64 位整数）
    memcpy(&stack[m->sp].value, maddr, 1);
    sext_8_64(&stack[m->sp].value.uint64);
    stack[m->sp].type = TYPE_I64;
    break;
  case I64Load8U:
    // 从内存拷贝 1 个字节无符号数到操作数栈顶（栈顶类型为 64 位整数）
    // 因为是无符号数，在转换为更大的数据类型时，只需简单地在开头添加 0
    // 占位，无需特殊转换
    memcpy(&stack[m->sp].value, maddr, 1);
    stack[m->sp].type = TYPE_I64;
    break;
  case I64Load16S:
    // 从内存拷贝 2 个字节有符号数到操作数栈顶（栈顶类型为 64 位整数）
    memcpy(&stack[m->sp].value, maddr, 2);
    sext_16_64(&stack[m->sp].value.uint64);
    stack[m->sp].type = TYPE_I64;
    break;
  case I64Load16U:
    // 从内存拷贝 2 个字节无符号数到操作数栈顶（栈顶类型为 64 位整数）
    // 因为是无符号数，在转换为更大的数据类型时，只需简单地在开头添加 0
    // 占位，无需特殊转换
    memcpy(&stack[m->sp].value, maddr, 2);
    stack[m->sp].type = TYPE_I64;
    break;
  case I64Load32S:
    // 从内存拷贝 4 个字节有符号数到操作数栈顶（栈顶类型为 64 位整数）
    memcpy(&stack[m->sp].value, maddr, 4);
    sext_32_64(&stack[m->sp].value.uint64);
    stack[m->sp].type = TYPE_I64;
    break;
  case I64Load32U:
    // 从内存拷贝 4 个字节无符号数到操作数栈顶（栈顶类型为 64 位整数）
    // 因为是无符号数，在转换为更大的数据类型时，只需简单地在开头添加 0
    // 占位，无需特殊转换
    memcpy(&stack[m->sp].value, maddr, 4);
    stack[m->sp].type = TYPE_I64;
    break;
  default:
    break;
  }
}

void memStore(Module *m, u8 opcode, Value *val, u8 *maddr) {
  switch (opcode) {
  case I32Store:
    // 将操作数栈顶值（栈顶值类型为 32 位整数）的前 4 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint32, 4);
    break;
  case I64Store:
    // 将操作数栈顶值（栈顶值类型为 64 位整数）的前 8 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint64, 8);
    break;
  case F32Store:
    // 将操作数栈顶值（栈顶值类型为 32 位浮点数）的前 4 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.f32, 4);
    break;
  case F64Store:
    // 将操作数栈顶值（栈顶值类型为 64 位浮点数）的前 8 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.f64, 8);
    break;
  case I32Store8:
    // 将操作数栈顶值（栈顶值类型为 32 位整数）的前 1 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint32, 1);
    break;
  case I32Store16:
    // 将操作数栈顶值（栈顶值类型为 32 位整数）的前 2 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint32, 2);
    break;
  case I64Store8:
    // 将操作数栈顶值（栈顶值类型为 64 位整数）的前 1 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint64, 1);
    break;
  case I64Store16:
    // 将操作数栈顶值（栈顶值类型为 64 位整数）的前 2 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint64, 2);
    break;
  case I64Store32:
    // 将操作数栈顶值（栈顶值类型为 64 位整数）的前 4 个字节拷贝到实际内存地址
    memcpy(maddr, &val->value.uint64, 4);
    break;
  default:
    break;
  }
}

boolean interpretCompInstrFC(Module *m, const u8 *bytes, Value *stack) {
  // 饱和截断指令
  // Wasm 支持的 4 种基本类型都是固定长度：i32 和 f32 类型占 4 字节，i64 和 f64
  // 类型占 8 字节 定长的数据类型只能表达有限的数值，因此对 2
  // 个某种类型的数进行计算，其结果可能会超出该类型的表达范围，也就是溢出：包括上溢和下溢
  // 针对溢出有 3 种处理方式：
  // 1. 环绕（Wrapping），整数运算通常采用这种方式。以 u32 类型为例，0xfffffffd
  // 和 0x04 相加导致溢出，结果为 0x01
  // 2.
  // 饱和（Saturation），浮点数运算通常采用这种方式，超出范围的值会被表示为正或负“无穷”（+Inf
  // / -Inf）
  // 3. 异常，例如整数除 0 通常会产生异常
  // 截断指令需要将浮点数截断为整数，所以可能会产生溢出，或者无法转换（比如
  // NaN）情况

  // 新增的 8 条饱和截断指令和上面的 8
  // 条非饱和截断指令是一一对应的，只是对于异常情况做了特殊处理， 比如将 NaN
  // 转换为
  // 0。再比如如果超出了类型能表达的范围，让该变量等于一个最大值或者最小值。 这
  // 8 条指令是通过一条特殊的操作码前缀 0xFC 引入的，操作码前缀 0xFC
  // 未来可能会用来增加其他指令。 为了保持统一，我们仍将 0xFC
  // 作为一个普通操作码，将跟在它后面的字节当作它的立即数，这样就可以认为只有一条饱和截断指令

  // 在读取一个字节，用来区分不同类型的浮点数和整数之间的转换
  u8 type = bytes[m->pc++];
  switch (type) {
  case I32TruncSatF32S:
    // 指令作用：将 32 位浮点数饱和截断为 32 有符号位整数（截掉小数部分）
    OP_I32_TRUNC_SAT_F32(stack[m->sp].value.int32, stack[m->sp].value.f32)
    stack[m->sp].type = TYPE_I32;
    break;
  case I32TruncSatF32U:
    // 指令作用：将 32 位浮点数截断为 32 位无符号整数（截掉小数部分）
    OP_U32_TRUNC_SAT_F32(stack[m->sp].value.uint32, stack[m->sp].value.f32)
    stack[m->sp].type = TYPE_I32;
    break;
  case I32TruncSatF64S:
    // 指令作用：将 64 位浮点数截断为 32 位有符号整数（截掉小数部分）
    OP_I32_TRUNC_SAT_F64(stack[m->sp].value.int32, stack[m->sp].value.f64)
    stack[m->sp].type = TYPE_I32;
    break;
  case I32TruncSatF64U:
    // 指令作用：将 64 位浮点数截断为 32 位无符号整数（截掉小数部分）
    OP_U32_TRUNC_SAT_F64(stack[m->sp].value.uint32, stack[m->sp].value.f64)
    stack[m->sp].type = TYPE_I32;
    break;
  case I64TruncSatF32S:
    // 指令作用：将 32 位浮点数截断为 64 位有符号整数（截掉小数部分）
    OP_I64_TRUNC_SAT_F32(stack[m->sp].value.int64, stack[m->sp].value.f32)
    stack[m->sp].type = TYPE_I64;
    break;
  case I64TruncSatF32U:
    // 指令作用：将 32 位浮点数截断为 64 位无符号整数（截掉小数部分）
    OP_U64_TRUNC_SAT_F32(stack[m->sp].value.uint64, stack[m->sp].value.f32)
    stack[m->sp].type = TYPE_I64;
    break;
  case I64TruncSatF64S:
    // 指令作用：将 64 位浮点数截断为 64 位有符号整数（截掉小数部分）
    OP_I64_TRUNC_SAT_F64(stack[m->sp].value.int64, stack[m->sp].value.f64)
    stack[m->sp].type = TYPE_I64;
    break;
  case I64TruncSatF64U:
    // 指令作用：将 64 位无符号浮点数截断为 64 位无符号整数（截掉小数部分）
    OP_U64_TRUNC_SAT_F64(stack[m->sp].value.uint64, stack[m->sp].value.f64)
    stack[m->sp].type = TYPE_I64;
    break;
  case MemoryInit: {
    // 指令作用：初始化被动数据段内存
    u32 dataidx = read_LEB128_unsigned(m, &m->pc, 32);
    u32 memidx = read_LEB128_unsigned(m, &m->pc, 8);
    // TODO: 实现 passive data segment
    // 将dataidx所指向的数据拷贝到memidx所指向的内存中
    // offset 的值应该在 操作数栈 内，而size值在解析时被保存。
    FATAL("Passive mode for data segment unimplemented\n")
    break;
  }
  case DataDrop: {
    // 指令作用：删除被动数据段内存
    u32 dataidx = read_LEB128_unsigned(m, &m->pc, 32);
    // TODO: 实现 passive data segment
    // 释放 dataidx 所指向的数据段内存
    FATAL("Passive mode for data segment unimplemented\n")
    break;
  }
  case MemoryCopy: {
    // 指令作用：复制内存
    u32 memidx = read_LEB128_unsigned(m, &m->pc, 8);
    u32 memidx2 = read_LEB128_unsigned(m, &m->pc, 8);
    (void)memidx;  // 暂不使用
    (void)memidx2; // 暂不使用
    i32 size = stack[m->sp--].value.int32;
    i32 srcOffset = stack[m->sp--].value.int32;
    i32 destOffset = stack[m->sp--].value.int32;
    if (size <= 0) {
      sprintf(exception, "MemoryCopy: invalid size: %d\n", size);
      return false;
    } else if (srcOffset + size > m->memory.cur_size ||
               destOffset + size > m->memory.cur_size) {
      sprintf(exception, "MemoryCopy: out of bounds memory access\n");
      return false;
    } else if (srcOffset < 0 || destOffset < 0) {
      sprintf(exception, "MemoryCopy: invalid memory address: %d, %d\n",
              srcOffset, destOffset);
      return false;
    }
    memcpy(m->memory.bytes + destOffset, m->memory.bytes + srcOffset, size);
  }
  case MemoryFill: {
    u32 memidx = read_LEB128_unsigned(m, &m->pc, 8);
    (void)memidx; // 暂不使用
    i32 size = stack[m->sp--].value.int32;
    i32 value = stack[m->sp--].value.int32;
    i32 offset = stack[m->sp--].value.int32;
    if (size <= 0) {
      sprintf(exception, "MemoryFill: invalid size: %d\n", size);
      return false;
    } else if (value < 0 || value > 255) {
      sprintf(exception, "MemoryFill: invalid value: %d\n", value);
      return false;
    } else if (offset < 0 || offset + size > m->memory.cur_size) {
      sprintf(exception, "MemoryFill: out of bounds memory access\n");
      return false;
    }
    memset(m->memory.bytes + offset, value, size);
  }
  case TableInit: {
    // 指令作用：初始化表格
    u32 elemidx = read_LEB128_unsigned(m, &m->pc, 32);
    u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);
    // TODO: 实现 passive table mode
    FATAL("Passive mode for table unimplemented\n")
    break;
  }
  case ElemDrop: {
    // 指令作用：删除表格元素
    u32 elemidx = read_LEB128_unsigned(m, &m->pc, 32);
    // TODO: 实现 passive table mode
    FATAL("Passive mode for table unimplemented\n")
    break;
  }
  case TableCopy: {
    // 指令作用：复制表格
    u32 destTableidx = read_LEB128_unsigned(m, &m->pc, 32);
    u32 srcTableidx = read_LEB128_unsigned(m, &m->pc, 32);
    i32 size = stack[m->sp--].value.int32;
    i32 srcOffset = stack[m->sp--].value.int32;
    i32 destOffset = stack[m->sp--].value.int32;

    if (size <= 0) {
      sprintf(exception, "TableCopy: invalid size: %d\n", size);
      return false;
    } else if (srcOffset + size > m->tables[srcTableidx].cur_size ||
               destOffset + size > m->tables[destTableidx].cur_size) {
      sprintf(exception, "TableCopy: out of bounds table access\n");
      return false;
    } else if (srcOffset < 0 || destOffset < 0) {
      sprintf(exception, "TableCopy: invalid table address: %d, %d\n",
              srcOffset, destOffset);
    }
    // TODO: 实现 table copy
    memcpy(m->tables[destTableidx].entries + destOffset,
           m->tables[srcTableidx].entries + srcOffset, size * TABLE_ENTRY_SIZE);
    break;
  }
  case TableGrow: {
    // 指令作用：扩充表格
    u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);
    u32 init = stack[m->sp--].value.uint32;
    u32 prev_size = m->tables[tableidx].cur_size;
    i32 growth = stack[m->sp].value.int32;
    if (growth <= 0 || prev_size + growth > m->tables[tableidx].max_size) {
      // 如果无法grow，则返回 -1 给操作数栈顶
      stack[m->sp].value.int32 = -1;
      return true;
    }

    m->tables[tableidx].cur_size = prev_size + growth;

    m->tables[tableidx].entries = arecalloc(
        m->tables[tableidx].entries, prev_size, m->tables[tableidx].cur_size,
        sizeof(u32), "Module.tables[idx].entries");

    for (u32 i = prev_size; i < m->tables[tableidx].cur_size; i++)
      m->tables[tableidx].entries[i] = init;

    stack[m->sp].value.int32 = prev_size;
    break;
  }
  case TableSize: {
    u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);
    stack[++m->sp].value.int32 = m->tables[tableidx].cur_size;
    stack[m->sp].type = TYPE_I32;
    break;
  }
  case TableFill: {
    u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);
    i32 size = stack[m->sp--].value.int32;
    i32 value = stack[m->sp--].value.int32;
    i32 offset = stack[m->sp--].value.int32;
    if (size <= 0) {
      sprintf(exception, "TableFill: invalid size: %d\n", size);
      return false;
    } else if (value < 0) {
      sprintf(exception, "TableFill: invalid value: %d\n", value);
      return false;
    } else if (offset < 0 || offset + size > m->tables[tableidx].cur_size) {
      sprintf(exception, "TableFill: out of bounds table access\n");
      return false;
    }
    for (u32 i = offset; i < offset + size; i++)
      m->tables[tableidx].entries[i] = value;
    break;
  }
  default:
    sprintf(exception, "unknown instruction: 0xFC %X\n", type);
    return false;
  }
  return true;
}

boolean interpret(Module *m) {
  const u8 *bytes = m->bytes;      // Wasm 二进制内容
  Value *stack = m->operand_stack; // 操作数栈
  u8 opcode;                       // 操作码
  u32 cur_pc; // 当前的程序计数器（即下一条即将执行的指令的地址）
  Block *block; // 控制块
  u8 value_type; // 控制块返回值的类型，为了方便实现，只考虑基本类型
  u32 cond;       // 保存在操作数栈顶的判断条件的值
  u32 depth;      // 跳转指令的目标标签索引
  u32 fidx;       // 函数索引
  u32 idx;        // 变量索引
  u8 typeVec[32]; // 存储selectType指令的类型集合
  u8 *maddr;      // 实际内存地址指针
  u32 addr;       // 用于计算相对内存地址
  u32 offset;     // 内存偏移量
  u32 i32Var1, i32Var2, i32Var3;    // 用于 I32 数值计算
  u64 i64Var1, i64Var2, i64Var3;    // 用于 I64 数值计算
  float f32Var1, f32Var2, f32Var3;  // 用于 F32 数值计算
  double f64Var1, f64Var2, f64Var3; // 用于 F64 数值计算

  while (m->pc < m->byte_cnt) {
    // printf("interpret: pc = %d\n", m->pc);
    opcode = bytes[m->pc]; // 读取指令中的操作码
    cur_pc = m->pc; // 保存程序计数器的值（即下一条即将执行的指令的地址）
    m->pc += 1; // 程序计数器加 1，即指向下一条指令

    switch (opcode) {
    /*
     * 控制指令--其他指令（2 条）
     * */
    case Unreachable:
      // 指令作用：引发运行时错误
      // 当执行 Unreachable 操作码时，则记录异常信息并返回 false 退出虚拟机执行
      sprintf(exception, "%s", "unreachable");
      return false;
    case Nop:
      // 指令作用：什么都不做
      // 注：Nop 即 No Operation 缩写
      continue;

    /*
     * 控制指令--结构化控制指令（3 条）
     * */
    case Block_:
    case Loop:
      // 指令作用：将当前控制块（block 或 loop
      // 类型）关联的栈帧压入到调用栈顶，成为当前栈帧

      // 该指令的立即数为控制块的返回值类型（占 1 个字节）
      // TODO: 暂时不需要控制块的返回值类型，故暂时忽略
      value_type = m->bytes[m->pc++];
      (void)value_type;

      // 如果调用栈溢出，则记录异常信息并返回 false 退出虚拟机执行
      if (m->call_stack_ptr >= CALL_STACK_SIZE) {
        sprintf(exception, "call stack exhausted");
        return false;
      }

      // 在 block_lookup 中根据 Loop/Block_ 操作码的地址查找对应的控制块
      // 注：block_lookup 索引就是控制块的起始地址，而控制块就是以
      // Block_/Loop/If 操作码为开头
      block = m->lookup[cur_pc];

      // 控制块（包含函数）被调用前，将【待调用的控制块（包含函数）关联的栈帧】压入到调用栈顶，成为当前栈帧，
      // 同时保存该栈帧被压入调用栈顶前的运行时状态，例如 sp fp ra 等
      push_block(m, block, m->sp);
      continue;
    case If:
      // 指令作用：将当前控制块（if 类型）关联的栈帧压入到调用栈顶，成为当前栈帧

      // 该指令的立即数为控制块的返回值类型（占 1 个字节）
      // TODO: 暂时不需要控制块的返回值类型，故暂时忽略
      value_type = m->bytes[m->pc++];
      (void)value_type;

      // 如果调用栈溢出，则记录异常信息并返回 false 退出虚拟机执行
      if (m->call_stack_ptr >= CALL_STACK_SIZE) {
        sprintf(exception, "call stack exhausted");
        return false;
      }

      // 在 block_lookup 中根据 If 操作码的地址查找对应的控制块
      // 注：block_lookup 索引就是控制块的起始地址，而控制块就是以
      // Block_/Loop/If 操作码为开头
      block = m->lookup[cur_pc];

      // 控制块（包含函数）被调用前，将【待调用的控制块（包含函数）关联的栈帧】压入到调用栈顶，成为当前栈帧，
      // 同时保存该栈帧被压入调用栈顶前的运行时状态，例如 sp fp ra 等
      push_block(m, block, m->sp);

      // 从操作数栈顶获取判断条件的值
      // 注：在调用 If 指令时，操作数栈顶保存的就是判断条件的值
      cond = stack[m->sp--].value.uint32;
      // 如果判断条件为 false，则将程序计数器 pc 设置为 else 控制块首地址或 if
      // 控制块结尾地址， 即跳过 if 分支的代码对应的指令，执行后面的指令
      if (cond == 0) {
        if (block->else_addr == 0) {
          // 如果不存在 else 分支，则跳转到 if 控制块结尾的下一条指令继续执行
          m->pc = block->br_addr + 1;
          // 在上面的 push_block 函数中 if
          // 控制块对应的栈帧已经被压入到调用栈且调用栈顶索引 csp 加 1，
          // 此时不需要执行 if 控制块的指令，所以调用栈顶索引需要减 1
          m->call_stack_ptr -= 1;
        } else {
          // 如果存在 else 分支，则执行 else
          // 分支代码对应的字节码的起始指令，也是 Else_ 指令的下一条指令
          m->pc = block->else_addr;
        }
      }
      continue;

    /*
     * 控制指令--伪指令（2 条）
     * 注：Else_ 和 End 指令只起分隔作用，故称为伪指令
     * */
    case Else_:
      // 指令作用：跳转到控制块的结尾指令继续执行

      // 获取当前栈帧对应的控制块
      block = m->call_stack[m->call_stack_ptr].block;
      // 跳转到控制块的结尾指令继续执行
      // 注：当上一个分支对应的指令流执行完成后，会执行到 Else_ 指令，则需要跳过
      // Else_ 指令后面的 else 分支对应的指令流，
      // 直接执行控制块的结尾指令，可以看出 Else_
      // 指令起到了分隔多个分支对应的指令流的作用
      m->pc = block->br_addr;
      continue;
    case End_:
      // 指令作用：控制块执行结束后，将关联的当前栈帧从调用栈顶中弹出，并根据具体情况决定是否退出虚拟机的执行

      // 当前控制块（包含函数）执行结束后，将关联的当前栈帧从调用栈顶中弹出，
      // 同时恢复该栈帧被压入调用栈顶前的运行时状态，例如 sp fp ra 等
      block = pop_block(m);

      // 如果 pop_block 函数返回 NULL，则说明有异常（具体逻辑可查看 pop_block
      // 函数）， 则直接返回 false 退出虚拟机执行
      if (block == NULL) {
        return false;
      }

      if (block->block_type == 0x00) {
        // 1. 当控制块类型为函数时，且调用栈为空（即 csp 为
        // -1），说明已经执行完顶层的控制块， 则直接返回 true
        // 退出虚拟机执行，否则继续执行下一条指令
        if (m->call_stack_ptr == -1) {
          return true;
        }
      } else if (block->block_type == 0x01) {
        // 2. 当控制块类型为初始化表达式时，说明只有一层控制块调用，则直接返回
        // true 退出虚拟机执行即可
        return true;
      }
      // 3. 当控制块的块类型为 block/loop/if，则继续执行下一条指令
      continue;

    /*
     * 控制指令--跳转指令（4 条）
     * */
    case Br:
      // 指令作用：跳转到目标控制块的跳转地址继续执行后面的指令

      // 该指令的立即数表示跳转的目标标签索引（占 4 个字节）
      // 另外该目标标签索引是相对的，例如为 0
      // 表示该指令所在的控制块定义的跳转标签， 为 1
      // 表示往外一层控制块定义的跳转标签， 为 2
      // 表示再往外一层控制块定义的跳转标签，以此类推
      depth = read_LEB128_unsigned(m, &m->pc, 32);
      // 将目标控制块关联的栈帧设置为当前栈帧
      m->call_stack_ptr -= (int)depth;
      // 跳转到目标控制块的跳转地址继续执行后面的指令
      m->pc = m->call_stack[m->call_stack_ptr].block->br_addr;
      continue;
    case BrIf:
      // 指令作用：根据判断条件决定是否跳转到目标控制块的跳转地址继续执行后面的指令

      // 该指令的立即数表示跳转的目标标签索引（占 4 个字节）
      // 另外该目标标签索引是相对的，例如为 0
      // 表示该指令所在的控制块定义的跳转标签， 为 1
      // 表示往外一层控制块定义的跳转标签， 为 2
      // 表示再往外一层控制块定义的跳转标签，以此类推
      depth = read_LEB128_unsigned(m, &m->pc, 32);
      // 将操作数栈顶值弹出，作为判断条件
      cond = stack[m->sp--].value.uint32;
      // 如果为真则跳转，否则不跳转
      if (cond) {
        // 将目标控制块关联的栈帧设置为当前栈帧
        m->call_stack_ptr -= (int)depth;
        // 跳转到目标控制块的跳转地址继续执行后面的指令
        m->pc = m->call_stack[m->call_stack_ptr].block->br_addr;
      }
      continue;
    case BrTable: {
      // 指令作用：根据运行时具体情况决定跳转到哪个目标控制块的跳转地址继续执行后面的指令

      // 该指令的立即数给定了 n+1 个跳转目标标签索引
      // 其中前 n 个目标标签索引构成一个索引表，后一个标签索引为默认索引
      // 最终跳转到哪一个目标标签索引，需要在运行期间才能决定

      // 该指令执行时，先从操作数栈顶弹出一个 i32 类型的值 m，
      // 如果 m 小于 n，则跳转到索引表第 m 个索引指向的目标标签处，
      // 否则跳转到默认索引指定的标签处

      // 读取目标标签索引的数量，也就是索引表的大小
      u32 count = read_LEB128_unsigned(m, &m->pc, 32);

      // 如果索引表超出了规定的最大值，则记录异常信息并直接返回 false
      // 退出虚拟机执行
      if (count > BR_TABLE_SIZE) {
        sprintf(exception, "br_table size %d exceeds max %d\n", count,
                BR_TABLE_SIZE);
        return false;
      }

      // 构造索引表
      for (u32 n = 0; n < count; n++) {
        m->br_Table[n] = read_LEB128_unsigned(m, &m->pc, 32);
      }

      // 读取默认索引
      depth = read_LEB128_unsigned(m, &m->pc, 32);

      // 从操作数栈顶弹出一个 i32 类型的值 m
      i32 didx = stack[m->sp--].value.int32;
      // 如果 m 小于索引表大小 n，则跳转到索引表第 m 个索引指向的目标标签处，
      // 否则跳转到默认索引指定的标签处
      if (didx >= 0 && didx < (i32)count) {
        depth = m->br_Table[didx];
      }

      // 将目标控制块关联的栈帧设置为当前栈帧
      m->call_stack_ptr -= (i32)depth;
      // 跳转到目标控制块的跳转地址继续执行后面的指令
      m->pc = m->call_stack[m->call_stack_ptr].block->br_addr;
      continue;
    }
    case Return:
      // 指令作用：直接跳出最外层控制块，最终效果是函数返回

      // 循环向外层控制块跳转，直到跳转到当前函数对应的控制块（也就是循环条件中判断是否是函数类型的代码块）
      while (m->call_stack_ptr >= 0 &&
             m->call_stack[m->call_stack_ptr].block->block_type != 0x00) {
        m->call_stack_ptr--;
      }
      // 直接跳到当前函数对应的控制块结尾处，即 End_ 指令处并执行该指令
      // 对应的当前栈帧弹出调用栈和退出虚拟机执行 是在 End_ 指令执行逻辑中
      m->pc = m->call_stack[m->call_stack_ptr].block->end_addr;
      continue;

    /*
     * 控制指令----函数调用指令（2 条）
     * */
    case Call:
      // 指令作用：调用指定函数
      // 注：Call
      // 指令要调用的函数是在编译期确定的，也就是说被调用函数的索引硬编码在 call
      // 指令的立即数中

      // 读取该指令的立即数，也就是被调用函数的索引（占 4 个字节）
      fidx = read_LEB128_unsigned(m, &m->pc, 32);

      // 如果函数索引值小于 m->import_func_count，则说明该函数为外部函数
      // 原因：在解析 Wasm 二进制文件内容时，首先解析导入段中的函数到
      // m->functions，然后再解析函数段中的函数到 m->functions
      if (fidx < m->import_func_cnt) {
        // TODO: 暂时忽略调用外部引入函数情况
      } else {
        // 如果调用栈溢出，则记录异常信息并返回 false 退出虚拟机执行
        if (m->call_stack_ptr >= CALL_STACK_SIZE) {
          sprintf(exception, "call stack exhausted");
          return false;
        }

        // printf("call function %d\n", fidx);
        // for (int i = m->sp; i >= 0; i--) {
        //   printf("%s\n", value_repr(&m->operand_stack[i]));
        // }

        // 调用函数前的设置，主要设置内容如下：
        // 1.
        // 将当前函数关联的栈帧压入到调用栈顶成为当前栈帧，同时保存该栈帧被压入调用栈顶前的运行时状态，例如
        // sp fp ra 等
        // 2. 将当前函数的局部变量压入到操作数栈顶（默认初始值为 0）
        // 3. 将函数的字节码部分的【起始地址】设置为
        // pc（即下一条待执行指令的地址），即开始执行函数字节码中的指令流
        setup_call(m, fidx);
      }
      continue;
    case CallIndirect: {
      // 指令作用：根据运行期间操作数栈顶的值调用指定函数
      // 注：在编译期只能确定被调用函数的类型（call_indirect
      // 指令的立即数里存放的是被调用函数的类型索引），
      // 具体调用哪个函数只有在运行期间根据操作数栈顶的值才能确定

      // 第一个立即数表示被调用函数的类型索引（占 4 个字节）
      u32 tidx = read_LEB128_unsigned(m, &m->pc, 32);

      // 第二个立即数为表索引（占 4 个字节）
      u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);

      // 操作数栈顶保存的值是【函数索引值】在表 table 中的索引
      u32 val = stack[m->sp--].value.uint32;
      // 如果该值大于或等于表 table 的最大值，则记录异常信息并返回 false
      // 退出虚拟机执行
      if (val >= m->tables[tableidx].max_size) {
        sprintf(exception, "undefined element 0x%x (max: 0x%x) in table", val,
                m->tables[tableidx].max_size);
        return false;
      }

      // 从表 table 中读取【函数索引值】
      fidx = m->tables[tableidx].entries[val];

      // 如果函数索引值小于 m->import_func_count，则说明该函数为外部函数
      // 原因：在解析 Wasm 二进制文件内容到内存时，是先解析导入段中的函数到
      // m->functions，然后再解析函数段中的函数到 m->functions
      if (fidx < m->import_func_cnt) {
        // TODO: 暂时忽略调用外部引入函数情况
      } else {
        // 通过函数索引获取到函数
        Block *func = &m->funcs[fidx];
        // 获取函数签名
        Type *ftype = func->type;

        // 如果调用栈溢出，则记录异常信息并返回 false 退出虚拟机执行
        if (m->call_stack_ptr >= CALL_STACK_SIZE) {
          sprintf(exception, "call stack exhausted");
          return false;
        }

        // 如果【实际函数类型】和【指令立即数中对应的函数类型】不相同，
        // 则记录异常信息并返回 false 退出虚拟机执行
        if (ftype->mask != m->types[tidx].mask) {
          sprintf(exception, "indirect call type mismatch (call type and "
                             "function type differ)");
          return false;
        }

        // 调用函数前的设置，主要设置内容如下：
        // 1.
        // 将当前函数关联的栈帧压入到调用栈顶成为当前栈帧，同时保存该栈帧被压入调用栈顶前的运行时状态，例如
        // sp fp ra 等
        // 2. 将当前函数的局部变量压入到操作数栈顶（默认初始值为 0）
        // 3. 将函数的字节码部分的【起始地址】设置为
        // pc（即下一条待执行指令的地址），即开始执行函数字节码中的指令流
        setup_call(m, fidx);

        // 由于 setup_call 函数中会将函数参数和局部变量压入操作数栈，
        // 所以可以校验【函数签名中声明的参数数量 +
        // 函数局部变量数量】和【压入操作数栈的函数参数和局部变量总数】是否相等，
        // 如果不相等则记录异常信息并返回 false 退出虚拟机执行
        if (ftype->param_cnt + func->local_count != m->sp - m->fp + 1) {
          sprintf(exception,
                  "indirect call type mismatch (param counts differ)");
          return false;
        }

        // 由于 setup_call 函数中会将函数参数和局部变量压入操作数栈，
        // 所以可以遍历【压入操作数栈的函数参数】的值，校验其类型和【函数签名中声明的参数类型】是否相等，
        // 如果不相等则记录异常信息并返回 false 退出虚拟机执行
        for (u32 n = 0; n < ftype->param_cnt; n++) {
          if (ftype->params[n] != m->operand_stack[m->fp + n].type) {
            sprintf(exception,
                    "indirect call type mismatch (param types differ)");
            return false;
          }
        }
      }
      continue;
    }

    /* 引用指令 */
    case RefNull: {
      // 指令作用：创建一个空引用
      // 注：RefNull 指令创建一个空引用，该引用的类型由操作数栈顶的值决定，
      // 该指令的操作数栈顶的值可以是 0x7f（i32 类型）、0x7e（i64
      // 类型）、0x7d（f32 类型）、0x7c（f64 类型） 或者 0x70（externref
      // 类型）、0x6f（funcref 类型）

      // 读取操作数栈顶的值，作为该引用的类型
      u32 type = m->bytes[m->pc++];
      // 根据操作数栈顶的值，创建空引用并压入操作数栈顶
      switch (type) {
      case 0x70:
        stack[++m->sp].type = TYPE_REF_FUNC;
        stack[m->sp].value.uint32 = 0;
        break;
      case 0x6f:
        stack[++m->sp].type = TYPE_REF_EXTERN;
        stack[m->sp].value.uint32 = 0;
        break;
      default:
        sprintf(exception, "invalid ref.null type 0x%x", type);
        return false;
      }
      continue;
    }

    case RefIsNull: {
      // 指令作用：判断操作数栈顶的引用是否为空
      // 注：RefIsNull 指令从操作数栈顶弹出一个引用，如果该引用为空，则压入 1
      // 到操作数栈顶，否则压入 0 到操作数栈顶

      // 从操作数栈顶弹出一个引用
      Value *val = &stack[m->sp--];
      if (val->type != TYPE_REF_FUNC && val->type != TYPE_REF_EXTERN) {
        sprintf(exception, "invalid ref.is_null operand type 0x%x", val->type);
        return false;
      }
      // 如果引用为空，则压入 1 到操作数栈顶；否则压入 0 到操作数栈顶
      if (val->value.uint32 == 0) {
        stack[++m->sp].value.uint32 = 1;
      } else {
        stack[++m->sp].value.uint32 = 0;
      }
      continue;
    }

    case RefFunc: {
      // 指令作用：创建一个函数引用
      // 注：RefFunc 指令创建一个函数引用，该引用的值由立即数决定

      // 读取函数索引
      fidx = read_LEB128_unsigned(m, &m->pc, 32);
      stack[++m->sp].type = TYPE_REF_FUNC;
      stack[m->sp].value.uint32 = fidx;
      continue;
    }

    /*
     * 参数指令（2 条）
     * */
    case Drop:
      // 指令作用：丢弃操作数栈顶值
      m->sp--;
      continue;
    case Select:
      // 指令作用：从栈顶弹出 3
      // 个操作数，根据最先弹出的操作数从其他两个操作数中选择一个压栈 如果为
      // true，则则将最后弹出的操作数压栈；如果为
      // false，则将中间弹出的操作数压栈。 注：最先弹出的操作数必须是 i32
      // 类型，其他 2 个操作数数相同类型就可以

      // 最先弹出的操作数必须是 i32 类型，否则报错
      ASSERT(stack[m->sp].type == TYPE_I32,
             "The type of operand stack top value need to be i32 when call "
             "select instruction \n")
      // 先从操作数栈弹出一个值作为判断条件
      cond = stack[m->sp--].value.uint32;

      // 先将次栈顶设置为栈顶，
      // 如果判断条件为 true，则将最后弹出的操作数压栈，
      // 最后弹出的操作数也就是当前的次栈顶的值，已经将其设置为栈顶值，所以后面无需再做任何操作
      m->sp--;

      // 如果判断条件为 false，则将中间弹出的操作数压栈，
      // 中间弹出的操作数压栈也就是 m->sp-- 之前的栈顶值，
      // 所以用 m->sp-- 之前的栈顶值覆盖掉  m->sp-- 之后的栈顶值即可
      if (!cond) {
        stack[m->sp] = stack[m->sp + 1];
      }
      continue;

    case SelectType: {
      // 指令作用：从栈顶弹出 3
      // 个操作数，根据最先弹出的操作数从其他两个操作数中选择一个压栈 注：
      // SelectType 指令和 Select 指令的区别在于，SelectType
      // 指令是带类型判断的，如果类型不对需要报错

      u32 count = read_LEB128_unsigned(m, &m->pc, 32);
      for (u32 i = 0; i < count; i++) {
        typeVec[i] = bytes[m->pc++];
      }
      // 目前仅支持一个类型，所以Vec里面只有一个值
      ASSERT(count == 1, "The count of typeVec need to be 1 when call "
                         "select_type instruction \n")
      ASSERT(stack[m->sp].type == TYPE_I32,
             "The type of operand stack top value need to be i32 when call "
             "select instruction \n")
      cond = stack[m->sp--].value.uint32;

      // 先将次栈顶设置为栈顶，
      m->sp--;
      if (typeVec[0] != stack[m->sp + 1].type ||
          typeVec[0] != stack[m->sp].type) {
        sprintf(
            exception, "select_type type mismatch expect %d %d but get %d %d",
            typeVec[0], typeVec[0], stack[m->sp + 1].type, stack[m->sp].type);
        return false;
      }
      if (!cond) {
        stack[m->sp] = stack[m->sp + 1];
      }
      continue;
    }

    /*
     * 变量指令--局部变量指令（3 条）
     * 指令作用：读写函数的参数和局部变量
     *
     * 注：每个函数关联的栈帧拥有一段操作数栈（多个函数栈帧共享同一个大的操作数栈），
     * 该函数栈帧的操作数栈的开头就存储局部变量，
     * 所以可以通过【函数栈帧的操作数栈底】加上【局部变量索引】来定位到该局部变量，即
     * m->fp + idx
     * */
    case LocalGet:
      // 指令作用：将指定局部变量压入到操作数栈顶

      // 该指令的立即数为局部变量的索引
      idx = read_LEB128_unsigned(m, &m->pc, 32);

      // 将指定局部变量的值压入到操作数栈顶
      stack[++m->sp] = stack[m->fp + idx];
      continue;
    case LocalSet:
      // 指令作用：将操作数栈顶的值弹出并保存到指定局部变量中

      // 该指令的立即数为局部变量的索引
      idx = read_LEB128_unsigned(m, &m->pc, 32);

      // 弹出操作数栈顶的值，将其保存到指定局部变量中
      stack[m->fp + idx] = stack[m->sp--];
      continue;
    case LocalTee:
      // 指令作用：将操作数栈顶值保存到指定局部变量中，但不弹出栈顶值

      // 该指令的立即数为局部变量的索引
      idx = read_LEB128_unsigned(m, &m->pc, 32);

      // 弹出操作数栈顶的值，将其保存到指定局部变量中（注意：不弹出栈顶值）
      stack[m->fp + idx] = stack[m->sp];
      continue;

    /*
     * 变量指令--全局变量指令（2 条）
     * 指令作用：读写全局变量
     * */
    case GlobalGet:
      // 指令作用：将指定全局变量压入到操作数栈顶

      // 该指令的立即数为全局变量的索引
      idx = read_LEB128_unsigned(m, &m->pc, 32);

      // 将指定局部变量的值压入到操作数栈顶
      stack[++m->sp] = m->globals[idx];
      continue;
    case GlobalSet:
      // 指令作用：操作数栈顶的值弹出并保存到指定全局变量中

      // 该指令的立即数为全局变量的索引
      idx = read_LEB128_unsigned(m, &m->pc, 32);

      // 弹出操作数栈顶的值，将其保存到指定全局变量中
      m->globals[idx] = stack[m->sp--];
      continue;

    /* 表指令 */
    case TableGet: {
      // 指令作用：从指定表中获取指定元素的值，并压入到操作数栈顶

      // 该指令的立即数为表的索引
      u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);
      // 操作数栈顶保存的值是【元素索引值】在表 table 中的索引
      u32 val = stack[m->sp--].value.uint32;
      // 如果该值大于或等于表 table 的最大值，则记录异常信息并返回 false
      // 退出虚拟机执行
      if (val >= m->tables[tableidx].max_size) {
        sprintf(exception, "undefined element 0x%x (max: 0x%x) in table", val,
                m->tables[tableidx].max_size);
        return false;
      }
      // 从表 table 中读取【元素索引值】
      // 将元素的值压入到操作数栈顶
      stack[++m->sp].value.uint32 = m->tables[tableidx].entries[val];
      continue;
    }

    case TableSet: {
      // 指令作用：将操作数栈顶的值弹出，并保存到指定表的指定元素中

      // 该指令的立即数为表的索引
      u32 tableidx = read_LEB128_unsigned(m, &m->pc, 32);
      // 操作数栈顶保存的值是【元素索引值】在表 table 中的索引
      u32 val = stack[m->sp--].value.uint32;
      // 如果该值大于或等于表 table 的最大值，则记录异常信息并返回 false
      // 退出虚拟机执行
      if (val >= m->tables[tableidx].max_size) {
        sprintf(exception, "undefined element 0x%x (max: 0x%x) in table", val,
                m->tables[tableidx].max_size);
        return false;
      }
      // 从操作数栈顶弹出一个值，将其保存到指定表的指定元素中
      m->tables[tableidx].entries[val] = stack[m->sp--].value.uint32;
      continue;
    }

      /*
       * 内存指令--内存加载指令（14 条）
       * 指令作用：从内存中加载数据，转换为适当类型的值，再压入操作数栈顶
       * */
    case I32Load ... I64Load32U:
      // 内存加载和存储指令都带有两个立即数：1.对齐方式 2.内存偏移量

      // 第一个立即数表示对齐方式
      // 保存的是以 2 为底，对齐字节数的对数，占 4 个字节
      // 例如 0 表示一字节（2^0）对齐，1 表示两字节（2^1）对齐，2
      // 表示四字节（2^2）对齐 对齐方式只起提示作用，目的是帮助 JIT/AOT
      // 编译器生成更优化的机器代码，对实际执行结果没有任何影响，暂时忽略
      read_LEB128_unsigned(m, &m->pc, 32);

      // 第二个立即数表示内存偏移量
      // 从操作数栈顶弹出一个 i32 类型的数，和内存偏移量 offset
      // 相加，就可以得到实际内存相对地址 注：操作数栈顶弹出的数和内存偏移量都是
      // 32 位无符号整数，所以 Wasm 实际拥有 33 比特的地址空间
      offset = read_LEB128_unsigned(m, &m->pc, 32);
      // 从操作数栈顶弹出一个 i32 类型的数（用于获取实际内存地址）
      addr = stack[m->sp--].value.uint32;

      // 获取实际内存地址
      maddr = m->memory.bytes + offset + addr;

      // TODO: 忽略校验 offset/addr/maddr 值的合法性
      if (maddr < m->memory.bytes ||
          maddr > m->memory.bytes + m->memory.cur_size * PAGE_SIZE) {
        sprintf(exception, "memory access out of bounds");
        return false;
      }

      // 将 0 作为初始值压入操作数栈顶
      stack[++m->sp].value.uint64 = 0;

      // 根据具体指令将实际内存地址里保存的数值拷贝到操作数栈顶
      memLoad(m, opcode, stack, maddr);
      continue;

    /*
     * 内存指令--内存存储指令（9 条）
     * 指令作用：将操作数栈顶值弹出并存储到内存中
     * */
    case I32Store ... I64Store32:
      // 内存加载和存储指令都带有两个立即数：1.对齐方式 2.内存偏移量

      // 第一个立即数表示对齐方式
      // 保存的是以 2 为底，对齐字节数的对数，占 4 个字节
      // 例如 0 表示一字节（2^0）对齐，1 表示两字节（2^1）对齐，2
      // 表示四字节（2^2）对齐 对齐方式只起提示作用，目的是帮助 JIT/AOT
      // 编译器生成更优化的机器代码，对实际执行结果没有任何影响，暂时忽略
      read_LEB128_unsigned(m, &m->pc, 32);

      // 第二个立即数表示内存偏移量
      // 从操作数栈顶弹出一个 i32 类型的数，和内存偏移量 offset
      // 相加，就可以得到实际内存相对地址 注：操作数栈顶弹出的数和内存偏移量都是
      // 32 位无符号整数，所以 Wasm 实际拥有 33 比特的地址空间
      offset = read_LEB128_unsigned(m, &m->pc, 32);

      // 获取操作数栈顶地址，并将栈顶弹出
      Value *val = &stack[m->sp--];

      // 再从操作数栈顶弹出一个 i32 类型的数（用于获取实际内存地址）
      addr = stack[m->sp--].value.uint32;
      // 获取实际内存地址
      maddr = m->memory.bytes + offset + addr;

      // TODO: 校验 offset/addr/maddr 值的合法性
      if (maddr < m->memory.bytes ||
          maddr > m->memory.bytes + m->memory.cur_size * PAGE_SIZE) {
        sprintf(exception, "memory access out of bounds");
        return false;
      }

      // 根据具体指令将数操作数栈顶值拷贝到实际内存地址
      memStore(m, opcode, val, maddr);
      continue;

    /*
     * 内存指令--size 指令
     * */
    case MemorySize:
      // 指令作用：将当前的内存页数以 i32 类型压入操作数栈顶

      // 该指令的立即数表示当前操作的是第几块内存（占 1 个内存）
      // 但由于当前 Wasm 规范规定最多只能导入或定义一块内存，所以目前必须为 0
      read_LEB128_unsigned(m, &m->pc, 32);

      // 将当前的内存页数以 i32 类型压入操作数栈顶
      stack[++m->sp].type = TYPE_I32;
      stack[m->sp].value.uint32 = m->memory.cur_size;
      continue;

    /*
     * 内存指令--grow 指令
     * */
    case MemoryGrow:
      // 指令作用：将内存增长若干页，并从操作数栈顶获取增长前的内存页数

      // 该指令的立即数表示当前操作的是第几块内存（占 1 个内存）
      // 但由于当前 Wasm 规范规定最多只能导入或定义一块内存，所以目前必须为 0
      read_LEB128_unsigned(m, &m->pc, 32);

      // 先保存当前内存页数
      u32 prev_pages = m->memory.cur_size;

      // 将操作数栈顶值作为内存要增长的页数
      i32 growth = stack[m->sp].value.int32;

      // 校验内存增长页数是否合法
      if (growth <= 0 || growth + prev_pages > m->memory.max_size) {
        // 如果内存增长页数为 0，
        // 或者内存增长页数加上当前内存页数后，超过了内存最大页数，
        stack[m->sp].value.int32 = -1;
        continue;
      }

      // 用刚刚保存的当前内存页数覆盖当前操作数栈顶值
      stack[m->sp].value.int32 = prev_pages;

      // 如果内存增长页数合法，则增加 growth 页内存
      m->memory.cur_size += growth;
      DEBUG("grow memory from %d to %d\n", prev_pages, m->memory.cur_size)
      i32 ret = wasm_grow_memory(m->pool, m, growth);
      if (ret != 0) {
        sprintf(exception, "memory grow failed");
        return false;
      }
      // m->memory.bytes = arecalloc(m->memory.bytes, prev_pages * PAGE_SIZE,
      //                             m->memory.cur_size * PAGE_SIZE, sizeof(u8),
      //                             "Module->memory.bytes");
      continue;

    /*
     * 数值指令--常量指令（4 条）
     *
     * 注：数值指令中除了常量指令之外，其余的数值指令都没有立即数
     * */
    case I32Const:
      // 指令作用：将指令的立即数以 i32 类型压入操作数栈顶

      stack[++m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = read_LEB128_signed(m, &m->pc, 32);
      continue;
    case I64Const:
      // 指令作用：将指令的立即数以 i64 类型压入操作数栈顶

      stack[++m->sp].type = TYPE_I64;
      stack[m->sp].value.int64 = (i64)read_LEB128_signed(m, &m->pc, 64);
      continue;
    case F32Const:
      // 指令作用：将指令的立即数以 f32 类型压入操作数栈顶

      stack[++m->sp].type = TYPE_F32;
      // LEB128
      // 编码仅针对整数，而该指令的立即数为浮点数，并没有被编码，而是直接写入到
      // Wasm 二进制文件中的
      memcpy(&stack[m->sp].value.f32, bytes + m->pc, 4);
      // memcpy(&m->pc, bytes + m->pc, 4);
      // 由于是直接将 4 个字节长度的立即数的值拷贝到栈顶，
      // 没有调用 read_LEB128_signed（该函数会实时更新 pc
      // 保存的值），所以程序计数器需要手动加 4
      m->pc += 4;
      continue;
    case F64Const:
      // 指令作用：将指令的立即数以 f64 类型压入操作数栈顶

      stack[++m->sp].type = TYPE_F64;
      // LEB128
      // 编码仅针对整数，而该指令的立即数为浮点数，并没有被编码，而是直接写入到
      // Wasm 二进制文件中的
      memcpy(&stack[m->sp].value.f64, bytes + m->pc, 8);
      // 由于是直接将 8 个字节长度的立即数的值拷贝到栈顶，
      // 没有调用 read_LEB_signed（该函数会实时更新 pc
      // 保存的值），所以程序计数器需要手动加 8
      m->pc += 8;
      continue;

    /*
     * 数值指令--测试指令（2 条）
     *
     * 注：测试指令是冗余的，完全可用常量指令和比较指令代替，
     * 但是考虑到判断一个数是否为 0
     * 是一种相当常见的操作，使用测试指令可以节约一条常量指令
     * */
    case I32Eqz:
      // 指令作用：判断操作数栈顶值（32 位整数）是否为 0

      // 获取栈顶操作数栈顶值（32 位整数），判断是否为 0，
      // 然后用判断结果（i32 类型的布尔值）覆盖当前操作数栈顶值
      stack[m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = stack[m->sp].value.uint32 == 0;
      continue;
    case I64Eqz:
      // 指令作用：判断操作数栈顶值（64 位整数）是否为 0

      // 获取栈顶操作数值（64 位整数），判断是否为 0，
      // 然后用判断结果（i32 类型的布尔值）覆盖当前操作数栈顶值
      stack[m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = stack[m->sp].value.uint64 == 0;
      continue;

    /*
     * 数值指令--比较指令（32 条）
     * */
    case I32Eq ... I32GeU:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（32
      // 位整数），根据具体指令对两个值进行比较，并用比较结果覆盖当前操作数栈顶值

      i32Var1 = stack[m->sp - 1].value.uint32;
      i32Var2 = stack[m->sp--].value.uint32;
      switch (opcode) {
      case I32Eq:
        i32Var3 = i32Var1 == i32Var2;
        break;
      case I32Ne:
        i32Var3 = i32Var1 != i32Var2;
        break;
      case I32LtS:
        i32Var3 = (i32)i32Var1 < (i32)i32Var2;
        break;
      case I32LtU:
        i32Var3 = i32Var1 < i32Var2;
        break;
      case I32GtS:
        i32Var3 = (i32)i32Var1 > (i32)i32Var2;
        break;
      case I32GtU:
        i32Var3 = i32Var1 > i32Var2;
        break;
      case I32LeS:
        i32Var3 = (i32)i32Var1 <= (i32)i32Var2;
        break;
      case I32LeU:
        i32Var3 = i32Var1 <= i32Var2;
        break;
      case I32GeS:
        i32Var3 = (i32)i32Var1 >= (i32)i32Var2;
        break;
      case I32GeU:
        i32Var3 = i32Var1 >= i32Var2;
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }
      // 注：比较的结果为布尔值，用 32 位整数表示
      stack[m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = i32Var3;
      continue;
    case I64Eq ... I64GeU:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（64
      // 位整数），根据具体指令对两个值进行比较，并用比较结果覆盖当前操作数栈顶值

      i64Var1 = stack[m->sp - 1].value.uint64;
      i64Var2 = stack[m->sp--].value.uint64;
      switch (opcode) {
      case I64Eq:
        i32Var3 = i64Var1 == i64Var2;
        break;
      case I64Ne:
        i32Var3 = i64Var1 != i64Var2;
        break;
      case I64LtS:
        i32Var3 = (i64)i64Var1 < (i64)i64Var2;
        break;
      case I64LtU:
        i32Var3 = i64Var1 < i64Var2;
        break;
      case I64GtS:
        i32Var3 = (i64)i64Var1 > (i64)i64Var2;
        break;
      case I64GtU:
        i32Var3 = i64Var1 > i64Var2;
        break;
      case I64LeS:
        i32Var3 = (i64)i64Var1 <= (i64)i64Var2;
        break;
      case I64LeU:
        i32Var3 = i64Var1 <= i64Var2;
        break;
      case I64GeS:
        i32Var3 = (i64)i64Var1 >= (i64)i64Var2;
        break;
      case I64GeU:
        i32Var3 = i64Var1 >= i64Var2;
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }
      // 注：比较的结果为布尔值，用 32 位整数表示
      stack[m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = i32Var3;
      continue;
    case F32Eq ... F32Ge:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（32
      // 位浮点数），根据具体指令对两个值进行比较，并用比较结果覆盖当前操作数栈顶值

      f32Var1 = stack[m->sp - 1].value.f32;
      f32Var2 = stack[m->sp].value.f32;
      m->sp -= 1;
      switch (opcode) {
      case F32Eq:
        i32Var3 = f32Var1 == f32Var2;
        break;
      case F32Ne:
        i32Var3 = f32Var1 != f32Var2;
        break;
      case F32Lt:
        i32Var3 = f32Var1 < f32Var2;
        break;
      case F32Gt:
        i32Var3 = f32Var1 > f32Var2;
        break;
      case F32Le:
        i32Var3 = f32Var1 <= f32Var2;
        break;
      case F32Ge:
        i32Var3 = f32Var1 >= f32Var2;
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }
      // 注：比较的结果为布尔值，用 32 位整数表示
      stack[m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = i32Var3;
      continue;
    case F64Eq ... F64Ge:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（64
      // 位浮点数），根据具体指令对两个值进行比较，并用比较结果覆盖当前操作数栈顶值

      f64Var1 = stack[m->sp - 1].value.f64;
      f64Var2 = stack[m->sp].value.f64;
      m->sp -= 1;
      switch (opcode) {
      case F64Eq:
        i32Var3 = f64Var1 == f64Var2;
        break;
      case F64Ne:
        i32Var3 = f64Var1 != f64Var2;
        break;
      case F64Lt:
        i32Var3 = f64Var1 < f64Var2;
        break;
      case F64Gt:
        i32Var3 = f64Var1 > f64Var2;
        break;
      case F64Le:
        i32Var3 = f64Var1 <= f64Var2;
        break;
      case F64Ge:
        i32Var3 = f64Var1 >= f64Var2;
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }
      // 注：比较的结果为布尔值，用 32 位整数表示
      stack[m->sp].type = TYPE_I32;
      stack[m->sp].value.int32 = i32Var3;
      continue;

    /*
     * 数值指令--算术指令（64 条）
     * */
    case I32Clz ... I32PopCnt:
      // 指令作用：获取操作数栈顶值（32
      // 位整数），根据指令对其进行相应计算，并用计算结果覆盖当前操作数栈顶值

      i32Var1 = stack[m->sp].value.uint32;
      switch (opcode) {
      case I32Clz:
        // 数值的二进制表示的位数
        i32Var3 = i32Var1 == 0 ? 32 : __builtin_clz(i32Var1);
        break;
      case I32Ctz:
        // 数值的二进制表示的末尾后面 0 的个数
        i32Var3 = i32Var1 == 0 ? 32 : __builtin_ctz(i32Var2);
        break;
      case I32PopCnt:
        // 数值的二进制表示中的 1 的个数
        i32Var3 = __builtin_popcount(i32Var1);
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }

      stack[m->sp].value.uint32 = i32Var3;
      continue;
    case I32Add ... I32Rotr:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（32
      // 位整数），根据具体指令对两个值进行计算，并用计算结果覆盖当前操作数栈顶值

      i32Var1 = stack[m->sp - 1].value.uint32;
      i32Var2 = stack[m->sp--].value.uint32;

      // 执行 I32DivS 和 I32RemU 之间的指令时，栈顶值 i32Var2不能为 0，
      // 如果为 0 则记录异常信息并返回 false 退出虚拟机执行
      if (opcode >= I32DivS && opcode <= I32RemU && i32Var2 == 0) {
        sprintf(exception, "integer divide by zero");
        return false;
      }

      switch (opcode) {
      case I32Add:
        // 加法
        i32Var3 = i32Var1 + i32Var2;
        break;
      case I32Sub:
        // 减法
        i32Var3 = i32Var1 - i32Var2;
        break;
      case I32Mul:
        // 乘法
        i32Var3 = i32Var1 * i32Var2;
        break;
      case I32DivS:
        // 除法（有符号）
        if (i32Var1 == 0x80000000 && i32Var2 == -1) {
          sprintf(exception, "integer overflow");
          return false;
        }
        i32Var3 = (i32)i32Var1 / (i32)i32Var2;
        break;
      case I32DivU:
        // 除法（无符号）
        i32Var3 = i32Var1 / i32Var2;
        break;
      case I32RemS:
        // 取余（有符号）
        if (i32Var1 == 0x80000000 && i32Var2 == -1) {
          i32Var3 = 0;
        } else {
          i32Var3 = (i32)i32Var1 % (i32)i32Var2;
        }
        break;
      case I32RemU:
        // 取余（无符号）
        i32Var3 = i32Var1 % i32Var2;
        break;
      case I32And:
        // 与
        i32Var3 = i32Var1 & i32Var2;
        break;
      case I32Or:
        // 或
        i32Var3 = i32Var1 | i32Var2;
        break;
      case I32Xor:
        // 异或
        i32Var3 = i32Var1 ^ i32Var2;
        break;
      case I32Shl:
        // 左移
        i32Var3 = i32Var1 << i32Var2;
        break;
      case I32ShrS:
        // 右移
        i32Var3 = ((i32)i32Var1) >> i32Var2;
        break;
      case I32ShrU:
        // 右移
        i32Var3 = i32Var1 >> i32Var2;
        break;
      case I32Rotl:
        // 循环左移
        i32Var3 = rotl32(i32Var1, i32Var2);
        break;
      case I32Rotr:
        // 循环右移
        i32Var3 = rotr32(i32Var1, i32Var2);
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }

      stack[m->sp].value.int32 = i32Var3;
      continue;
    case I64Clz ... I64PopCnt:
      // 指令作用：获取操作数栈顶值（64
      // 位整数），根据指令对其进行相应计算，并用计算结果覆盖当前操作数栈顶值

      i64Var1 = stack[m->sp].value.uint64;

      switch (opcode) {
      case I64Clz:
        // 数值的二进制表示的位数
        i64Var3 = i64Var1 == 0 ? 64 : __builtin_clzll(i64Var1);
        break;
      case I64Ctz:
        // 数值的二进制表示的末尾后面 0 的个数
        i64Var3 = i64Var1 == 0 ? 64 : __builtin_ctzll(i64Var1);
        break;
      case I64PopCnt:
        // 数值的二进制表示中的 1 的个数
        i64Var3 = __builtin_popcountll(i64Var1);
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }

      stack[m->sp].value.uint64 = i64Var3;
      continue;
    case I64Add ... I64Rotr:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（64
      // 位整数），根据具体指令对两个值进行计算，并用计算结果覆盖当前操作数栈顶值

      i64Var1 = stack[m->sp - 1].value.uint64;
      i64Var2 = stack[m->sp--].value.uint64;

      // 执行 I64DivS 和 I64RemU 之间的指令时，栈顶值 e 不能为 0，
      // 如果为 0 则记录异常信息并返回 false 退出虚拟机执行
      if (opcode >= I64DivS && opcode <= I64RemU && i64Var2 == 0) {
        sprintf(exception, "integer divide by zero");
        return false;
      }

      switch (opcode) {
      case I64Add:
        // 加法
        i64Var3 = i64Var1 + i64Var2;
        break;
      case I64Sub:
        // 减法
        i64Var3 = i64Var1 - i64Var2;
        break;
      case I64Mul:
        // 乘法
        i64Var3 = i64Var1 * i64Var2;
        break;
      case I64DivS:
        // 除法（有符号）
        if (i64Var1 == 0x8000000000000000 && i64Var2 == -1) {
          sprintf(exception, "integer overflow");
          return false;
        }
        i64Var3 = (i64)i64Var1 / (i64)i64Var2;
        break;
      case I64DivU:
        // 除法（无符号）
        i64Var3 = i64Var1 / i64Var2;
        break;
      case I64RemS:
        // 取余（有符号）
        if (i64Var1 == 0x8000000000000000 && i64Var2 == -1) {
          i64Var3 = 0;
        } else {
          i64Var3 = (i64)i64Var1 % (i64)i64Var2;
        }
        break;
      case I64RemU:
        // 取余（无符号）
        i64Var3 = i64Var1 % i64Var2;
        break;
      case I64And:
        // 与
        i64Var3 = i64Var1 & i64Var2;
        break;
      case I64Or:
        // 或
        i64Var3 = i64Var1 | i64Var2;
        break;
      case I64Xor:
        // 异或
        i64Var3 = i64Var1 ^ i64Var2;
        break;
      case I64Shl:
        // 左移
        i64Var3 = i64Var1 << i64Var2;
        break;
      case I64ShrS:
        // 右移
        i64Var3 = ((i64)i64Var1) >> i64Var2;
        break;
      case I64ShrU:
        // 右移
        i64Var3 = i64Var1 >> i64Var2;
        break;
      case I64Rotl:
        // 循环左移
        i64Var3 = rotl64(i64Var1, i64Var2);
        break;
      case I64Rotr:
        // 循环右移
        i64Var3 = rotr64(i64Var1, i64Var2);
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }

      stack[m->sp].value.uint64 = i64Var3;
      continue;
    case F32Abs:
      // 取绝对值（32 位浮点型）
      stack[m->sp].value.f32 = fabsf(stack[m->sp].value.f32);
      continue;
    case F32Neg:
      // 取反（32 位浮点型）
      stack[m->sp].value.f32 = -stack[m->sp].value.f32;
      continue;
    case F32Ceil:
      // 获取大于或等于操作数栈顶值的最小的整数值（32 位浮点型）
      stack[m->sp].value.f32 = ceilf(stack[m->sp].value.f32);
      continue;
    case F32Floor:
      // 获取小于或等于操作数栈顶值的最小的整数值（32 位浮点型）
      stack[m->sp].value.f32 = floorf(stack[m->sp].value.f32);
      continue;
    case F32Trunc:
      // 将小数部分截去，保留整数（32 位浮点型）
      stack[m->sp].value.f32 = truncf(stack[m->sp].value.f32);
      continue;
    case F32Nearest:
      // 获取最接近操作数栈顶值的整数，如果有 2 个数同样接近，则取偶数的整数（32
      // 位浮点型）
      stack[m->sp].value.f32 = rintf(stack[m->sp].value.f32);
      continue;
    case F32Sqrt:
      // 取平方根（32 位浮点型）
      stack[m->sp].value.f32 = sqrtf(stack[m->sp].value.f32);
      continue;
    case F32Add ... F32CopySign:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（32
      // 位浮点数），根据具体指令对两个值进行计算，并用计算结果覆盖当前操作数栈顶值

      f32Var1 = stack[m->sp - 1].value.f32;
      f32Var2 = stack[m->sp--].value.f32;

      switch (opcode) {
      case F32Add:
        // 加法
        f32Var3 = f32Var1 + f32Var2;
        break;
      case F32Sub:
        // 减法
        f32Var3 = f32Var1 - f32Var2;
        break;
      case F32Mul:
        // 乘法
        f32Var3 = f32Var1 * f32Var2;
        break;
      case F32Div:
        // 除法
        if (f32Var2 == 0) {
          sprintf(exception, "integer divide by zero");
          return false;
        }
        f32Var3 = f32Var1 / f32Var2;
        break;
      case F32Min:
        // 取两者之间的最小值
        f32Var3 = wa_fminf(f32Var1, f32Var2);
        break;
      case F32Max:
        // 取两者之间的最大值
        f32Var3 = wa_fmaxf(f32Var1, f32Var2);
        break;
      case F32CopySign:
        // 获取带有第二个浮点数符号的第一个浮点数
        // 注：signbit 函数用于判断参数的符号位的正负，为负的时候返回
        // true，否则返回 false
        f32Var3 = signbit(f32Var2) ? -fabsf(f32Var1) : fabsf(f32Var1);
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }

      stack[m->sp].value.f32 = f32Var3;
      continue;
    case F64Abs:
      // 取绝对值（64 位浮点型）
      stack[m->sp].value.f32 = (float)fabs(stack[m->sp].value.f64);
      continue;
    case F64Neg:
      // 取反（64 位浮点型）
      stack[m->sp].value.f64 = -stack[m->sp].value.f64;
      continue;
    case F64Ceil:
      // 获取大于或等于操作数栈顶值的最小的整数值（64 位浮点型）
      stack[m->sp].value.f64 = ceil(stack[m->sp].value.f64);
      continue;
    case F64Floor:
      // 获取小于或等于操作数栈顶值的最小的整数值（64 位浮点型）
      stack[m->sp].value.f64 = floor(stack[m->sp].value.f64);
      continue;
    case F64Trunc:
      // 将小数部分截去，保留整数（64 位浮点型）
      stack[m->sp].value.f64 = trunc(stack[m->sp].value.f64);
      continue;
    case F64Nearest:
      // 获取最接近操作数栈顶值的整数，如果有 2 个数同样接近，则取偶数的整数（64
      // 位浮点型）
      stack[m->sp].value.f64 = rint(stack[m->sp].value.f64);
      continue;
    case F64Sqrt:
      // 取平方根（64 位浮点型）
      stack[m->sp].value.f64 = sqrt(stack[m->sp].value.f64);
      continue;
    case F64Add ... F64CopySign:
      // 指令作用：获取操作数栈的栈顶和次栈顶的值（64
      // 位浮点数），根据具体指令对两个值进行计算，并用计算结果覆盖当前操作数栈顶值

      f64Var1 = stack[m->sp - 1].value.f64;
      f64Var2 = stack[m->sp--].value.f64;

      switch (opcode) {
      case F64Add:
        // 加法
        f64Var3 = f64Var1 + f64Var2;
        break;
      case F64Sub:
        // 减法
        f64Var3 = f64Var1 - f64Var2;
        break;
      case F64Mul:
        // 乘法
        f64Var3 = f64Var1 * f64Var2;
        break;
      case F64Div:
        // 除法
        if (f64Var2 == 0) {
          sprintf(exception, "integer divide by zero");
          return false;
        }
        f64Var3 = f64Var1 / f64Var2;
        break;
      case F64Min:
        // 取两者之间的最小值
        f64Var3 = wa_fmin(f64Var1, f64Var2);
        break;
      case F64Max:
        // 取两者之间的最大值
        f64Var3 = wa_fmax(f64Var1, f64Var2);
        break;
      case F64CopySign:
        // 获取带有第二个浮点数符号的第一个浮点数
        // 注：signbit 函数用于判断参数的符号位的正负，为负的时候返回
        // true，否则返回 false
        f64Var3 = signbit(f64Var2) ? -fabs(f64Var1) : fabs(f64Var1);
        break;
      default:
        sprintf(exception, "unknown instruction: 0x%x", opcode);
        return false;
      }

      stack[m->sp].value.f64 = f64Var3;
      continue;

    /*
     * 数值指令--类型转换指令（31 条）
     *
     * 注：类型转换指令的助记符是 t'.conv_t，
     * 其中操作数在类型转换之前的类型是 t，之后的类型是 t'，转换操作是 conv
     * */
    case I32WrapI64:
      // 指令作用：将 64 位整数截断为 32 位整数
      stack[m->sp].value.uint64 &= 0x00000000ffffffff;
      stack[m->sp].type = TYPE_I32;
      continue;
    case I32TruncF32S:
      // 指令作用：将 32 位浮点数截断为 32 有符号位整数（截掉小数部分）
      OP_I32_TRUNC_F32(stack[m->sp].value.int32, stack[m->sp].value.f32)
      stack[m->sp].type = TYPE_I32;
      continue;
    case I32TruncF32U:
      // 指令作用：将 32 位浮点数截断为 32 位无符号整数（截掉小数部分）
      OP_U32_TRUNC_F32(stack[m->sp].value.uint32, stack[m->sp].value.f32)
      stack[m->sp].type = TYPE_I32;
      continue;
    case I32TruncF64S:
      // 指令作用：将 64 位浮点数截断为 32 位有符号整数（截掉小数部分）
      OP_I32_TRUNC_F64(stack[m->sp].value.int32, stack[m->sp].value.f64)
      stack[m->sp].type = TYPE_I32;
      continue;
    case I32TruncF64U:
      // 指令作用：将 64 位浮点数截断为 32 位无符号整数（截掉小数部分）
      OP_U32_TRUNC_F64(stack[m->sp].value.uint32, stack[m->sp].value.f64)
      stack[m->sp].type = TYPE_I32;
      continue;
    case I64ExtendI32S:
      // 指令作用：将 32 位有符号整数位数拉升为 64 位整数
      stack[m->sp].value.uint64 = stack[m->sp].value.uint32;
      sext_32_64(&stack[m->sp].value.uint64);
      stack[m->sp].type = TYPE_I64;
      continue;
    case I64ExtendI32U:
      // 指令作用：将 32 位无符号整数位数拉升为 64 位整数
      stack[m->sp].value.uint64 = stack[m->sp].value.uint32;
      stack[m->sp].type = TYPE_I64;
      continue;
    case I64TruncF32S:
      // 指令作用：将 32 位浮点数截断为 64 位有符号整数（截掉小数部分）
      OP_I64_TRUNC_F32(stack[m->sp].value.int64, stack[m->sp].value.f32)
      stack[m->sp].type = TYPE_I64;
      continue;
    case I64TruncF32U:
      // 指令作用：将 32 位浮点数截断为 64 位无符号整数（截掉小数部分）
      OP_U64_TRUNC_F32(stack[m->sp].value.uint64, stack[m->sp].value.f32)
      stack[m->sp].type = TYPE_I64;
      continue;
    case I64TruncF64S:
      // 指令作用：将 64 位浮点数截断为 64 位有符号整数（截掉小数部分）
      OP_I64_TRUNC_F64(stack[m->sp].value.int64, stack[m->sp].value.f64)
      stack[m->sp].type = TYPE_I64;
      continue;
    case I64TruncF64U:
      // 指令作用：将 64 位无符号浮点数截断为 64 位无符号整数（截掉小数部分）
      OP_U64_TRUNC_F64(stack[m->sp].value.uint64, stack[m->sp].value.f64)
      stack[m->sp].type = TYPE_I64;
      continue;
    case F32ConvertI32S:
      // 指令作用：将 32 位有符号整数转化为 32 位浮点数
      stack[m->sp].value.f32 = (float)stack[m->sp].value.int32;
      stack[m->sp].type = TYPE_F32;
      continue;
    case F32ConvertI32U:
      // 指令作用：将 32 位无符号整数转化为 32 位浮点数
      stack[m->sp].value.f32 = (float)stack[m->sp].value.uint32;
      stack[m->sp].type = TYPE_F32;
      continue;
    case F32ConvertI64S:
      // 指令作用：将 64 位有符号整数转化为 32 位浮点数
      stack[m->sp].value.f32 = (float)stack[m->sp].value.int64;
      stack[m->sp].type = TYPE_F32;
      continue;
    case F32ConvertI64U:
      // 指令作用：将 64 位无符号整数转化为 32 位浮点数
      stack[m->sp].value.f32 = (float)stack[m->sp].value.uint64;
      stack[m->sp].type = TYPE_F32;
      continue;
    case F32DemoteF64:
      // 指令作用：将 64 位浮点数精度降低到 32 位
      stack[m->sp].value.f32 = (float)stack[m->sp].value.f64;
      stack[m->sp].type = TYPE_F32;
      continue;
    case F64ConvertI32S:
      // 指令作用：将 32 位有符号整数转化为 64 位浮点数
      stack[m->sp].value.f64 = (double)stack[m->sp].value.int32;
      stack[m->sp].type = TYPE_F64;
      continue;
    case F64ConvertI32U:
      // 指令作用：将 32 位无符号整数转化为 64 位浮点数
      stack[m->sp].value.f64 = (double)stack[m->sp].value.uint32;
      stack[m->sp].type = TYPE_F64;
      continue;
    case F64ConvertI64S:
      // 指令作用：将 64 位有符号整数转化为 64 位浮点数
      stack[m->sp].value.f64 = (double)stack[m->sp].value.int64;
      stack[m->sp].type = TYPE_F64;
      continue;
    case F64ConvertI64U:
      // 指令作用：将 64 位无符号整数转化为 64 位浮点数
      stack[m->sp].value.f64 = (double)stack[m->sp].value.uint64;
      stack[m->sp].type = TYPE_F64;
      continue;
    case F64PromoteF32:
      // 指令作用：将 32 位浮点数精度提升到 64 位
      stack[m->sp].value.f64 = (double)stack[m->sp].value.f32;
      stack[m->sp].type = TYPE_F64;
      continue;
    case I32ReinterpretF32:
      // 指令作用：将 32 位浮点数重新解释为 32 位整数类型，但不改变比特位
      stack[m->sp].type = TYPE_I32;
      continue;
    case I64ReinterpretF64:
      // 指令作用：将 64 位浮点数重新解释为 64 位整数类型，但不改变比特位
      stack[m->sp].type = TYPE_I64;
      continue;
    case F32ReinterpretI32:
      // 指令作用：将 32 位整数重新解释为 32 位浮点数类型，但不改变比特位
      stack[m->sp].type = TYPE_F32;
      continue;
    case F64ReinterpretI64:
      // 指令作用：将 64 位整数重新解释为 64 位浮点数类型，但不改变比特位
      stack[m->sp].type = TYPE_F64;
      continue;
    case I32Extend8S:
      // 指令作用：将 8 位有符号整数位数拉升为 32 位整数
      stack[m->sp].value.int32 = ((i32)(i8)stack[m->sp].value.int32);
      continue;
    case I32Extend16S:
      // 指令作用：将 16 位有符号整数位数拉升为 32 位整数
      stack[m->sp].value.int32 = ((i32)(i16)stack[m->sp].value.int32);
      continue;
    case I64Extend8S:
      // 指令作用：将 8 位有符号整数位数拉升为 64 位整数
      stack[m->sp].value.int64 = ((i64)(i8)stack[m->sp].value.int64);
      continue;
    case I64Extend16S:
      // 指令作用：将 16 位有符号整数位数拉升为 64 位整数
      stack[m->sp].value.int64 = ((i64)(i16)stack[m->sp].value.int64);
      continue;
    case I64Extend32S:
      // 指令作用：将 32 位有符号整数位数拉升为 64 位整数
      stack[m->sp].value.int64 = ((i64)(i32)stack[m->sp].value.int64);
      continue;
    case CompInstrFC_: {
      if (!interpretCompInstrFC(m, bytes, stack))
        return false;
      continue;
    }
    default:
      // 无法识别的非法操作码（不在 Wasm 规定的字节码）
      sprintf(exception, "unknown opcode: 0x%x", opcode);
      return false;
    }
    if (m->pc >= m->byte_cnt) {
      // 指令指针超出范围
      printf("pc: %d, byte_cnt: %d\n", m->pc, m->byte_cnt);
      printf("op: 0x%x, stack: %d\n", opcode, m->sp);
    }
  }

  // 正常情况不会执行到这里
  // printf("pc: %d, byte_cnt: %d\n", m->pc, m->byte_cnt);
  // printf("mem: %d, stack: %d\n", m->memory.cur_size, m->sp);
  printf("opcode 0x%x\n", opcode);
  sprintf(exception, "may be an interpreter bug");
  return false;
}
