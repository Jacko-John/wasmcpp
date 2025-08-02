#include "interpreter.h"
#include "module.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

int main(int argc, char **argv) {
  char *mod_path;    // Wasm 模块文件路径
  u8 *bytes = NULL;  // Wasm 模块文件映射的内存
  int byte_count;    // Wasm 模块文件映射的内存大小
  char *line = NULL; // 指向每行输入的字符串的指针
  int res; // 调用函数过程中的返回值，true 表示函数调用成功，false
           // 表示函数调用失败

  // 如果参数数量不为 2，则报错并提示正确调用方式，然后退出
  if (argc != 2) {
    fprintf(stderr, "The right usage is:\n%s WASM_FILE_PATH\n", argv[0]);
    return 2;
  }

  // 第二个参数即 Wasm 文件路径
  mod_path = argv[1];

  // 加载 Wasm 模块，并映射到内存中
  bytes = mmap_file(mod_path, &byte_count);

  // 如果 Wasm 模块文件映射的内存为 NULL，则报错提示
  if (bytes == NULL) {
    fprintf(stderr, "Could not load %s", mod_path);
    return 2;
  }

  // 解析 Wasm 模块，即将 Wasm 二进制格式转化成内存格式
  Module *m = load_module(bytes, byte_count);

  // 起始函数 m->start_function
  // 是在【模块完成初始化后】，【被导出函数可调用之前】自动被调用的函数
  // 可以将起始函数视为一种初始化全局变量或内存的函数，且起始函数必须处于本地模块内部，不能是从外部导入的函数

  // m->start_function 初始赋值为 -1
  // 在解析 Wasm 二进制文件中的起始段时，start_function
  // 会被赋值为起始段中保存的起始函数索引（在本地模块所有函数的索引） 所以
  // m->start_function 不为 -1，说明本地模块存在起始函数，
  // 需要在本地模块已完成初始化后，且本地模块的导出函数被调用之前，执行本地模块的起始函数

  INFO("Module loaded successfully\n");
  INFO("Start function index: %d\n", m->start_func);

  if (m->start_func == -1) {
    INFO("No start function found in module\n");
    INFO("Find start function from exports\n");
    for (int i = 0; i < m->export_cnt; i++) {
      if (m->exports[i].type == IMPORT_FUNC &&
          strcmp(m->exports[i].name, "main") == 0) {
        Block *b = m->exports[i].value;
        m->start_func = b->func_idx;
        INFO("Found start function index: %d\n", m->start_func);
        break;
      }
    }
  }
  // 保存起始函数索引到 fidx
  u32 fidx = m->start_func;

  if (fidx == -1) {
    INFO("No start function found in exports\n");
    return 0;
  }

  // 起始函数必须处于本地模块内部，不能是从外部导入的函数
  // 注：从外部模块导入的函数在本地模块的所有函数中的前部分，可参考上面解析
  // Wasm 二进制文件导入段中处理外部模块导入函数的逻辑
  ASSERT(fidx >= m->import_func_cnt,
         "Start function should be local function of native module\n")

  // 调用 Wasm 模块的起始函数
  double start_time = clock();
  boolean result = invoke(m, fidx);
  double end_time = clock();
  INFO("Start function returned %s in %f seconds\n", result ? "true" : "false",
       (end_time - start_time) / CLOCKS_PER_SEC);

  // 虚拟机在执行起始函数的字节码中的指令，如果遇到错误会返回
  // false，否则顺利执行完成后会返回 true 如果为
  // false，则将运行时（虚拟机执行指令过程）收集的异常信息打印出来
  if (!result) {
    FATAL("Exception: %s\n", exception)
  }
  // }
  INFO("Current Memory: %d, Memory Pool: %d, Hit_count: %d\n",
       m->memory.cur_size, m->pool->cur_size, m->pool->hit_cnt)
  for (int i = m->sp; i >= 0; i--) {
    printf("%s\n", value_repr(&m->operand_stack[i]));
  }

  // u8 *mem = m->memory.bytes;
  // u32 offset = m->globals[0].value.uint32;

  // for (int i = 0; i < 21; i++) {
  //   i64 val = 0;
  //   memcpy(&val, mem + 2048 + i * 8, 8);
  //   printf("%lld\n", val);
  // }

  return 0;
}
