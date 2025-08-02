#include "utils.h"
#include "module.h"
#include <dlfcn.h>
#include <fcntl.h>
#include <math.h>
#include <sys/mman.h>
#include <sys/stat.h>

char exception[4096];

// 查找动态库中的 symbol
// 如果解析成功则返回 true
// 如果解析失败则返回 false 并设置 err
boolean resolve_sym(char *filename, char *symbol, void **val, char **err) {
  void *handle = NULL;
  dlerror();

  if (filename) {
    handle = dlopen(filename, RTLD_LAZY);
    if (!handle) {
      *err = dlerror();
      return false;
    }
  }

  // 查找动态库中的 symbol
  // 根据 动态链接库 操作句柄 (handle) 与符号
  // (symbol)，返回符号对应的地址。使用这个函数不但可以获取函数地址，也可以获取变量地址。
  // handle：由 dlopen 打开动态链接库后返回的指针；
  // symbol：要求获取的函数或全局变量的名称。
  // 返回值：指向函数的地址，供调用使用。
  *val = dlsym(handle, symbol);

  if ((*err = dlerror()) != NULL) {
    return false;
  }
  return true;
}

// 基于函数签名计算唯一的掩码值
u64 get_type_mask(Type *type) {
  u64 mask = 0x80;
  u32 res_cnt = type->result_cnt;
  if (type->result_cnt + type->param_cnt > 15) {
    res_cnt = 15 - type->param_cnt;
  }
  for (u32 i = 0; i < res_cnt; i++) {
    mask |= 0x80 - type->results[i];
    mask <<= 4;
  }

  for (u32 i = 0; i < type->param_cnt; i++) {
    mask <<= 4;
    mask |= 0x80 - type->params[i];
  }

  return mask;
}

// 初始化 block_types 数组
u32 block_type_results[4][1] = {{TYPE_I32}, {TYPE_I64}, {TYPE_F32}, {TYPE_F64}};
Type block_types[5] = {
    {
        .param_cnt = 0,
        .params = NULL,
        .result_cnt = 0,
        .results = NULL,
        .mask = 0,
    },
    {
        .param_cnt = 0,
        .params = NULL,
        .result_cnt = 1,
        .results = block_type_results[0],
        .mask = 0,
    },
    {
        .param_cnt = 0,
        .params = NULL,
        .result_cnt = 1,
        .results = block_type_results[1],
        .mask = 0,
    },
    {
        .param_cnt = 0,
        .params = NULL,
        .result_cnt = 1,
        .results = block_type_results[2],
        .mask = 0,
    },
    {
        .param_cnt = 0,
        .params = NULL,
        .result_cnt = 1,
        .results = block_type_results[3],
        .mask = 0,
    },

};

Type *parse_block_type(const Module *m, const u8 *bytes, u32 pos) {
  u8 value_type = bytes[pos];
  if ((value_type & 0x80) == 0) {
    // 在 block_types 数组中查找 value_type 对应的类型
    switch (value_type) {
    case TYPE_EMPTY:
      return &block_types[0];
    case TYPE_I32:
      return &block_types[1];
    case TYPE_I64:
      return &block_types[2];
    case TYPE_F32:
      return &block_types[3];
    case TYPE_F64:
      return &block_types[4];
    default:
      FATAL("Invalid block_type value_type: %d\n", value_type)
    }
  } else {
    // 获取Type Section中的类型
    u32 tidx = read_LEB128_unsigned(m, &pos, 32);
    return &m->types[tidx];
  }
}

Type *get_block_type(u8 value_type) {
  switch (value_type) {
  case TYPE_EMPTY:
    return &block_types[0];
  case TYPE_I32:
    return &block_types[1];
  case TYPE_I64:
    return &block_types[2];
  case TYPE_F32:
    return &block_types[3];
  case TYPE_F64:
    return &block_types[4];
  default:
    FATAL("Invalid block_type value_type: %d\n", value_type)
  }
}

// 符号扩展 (sign extension)
// 分以下两种情况：
// 1. 将无符号数转换为更大的数据类型：
// 只需简单地在开头添加 0 至所需位数，这种运算称为 0 扩展
// 2. 将有符号数转换为更大的数据类型：
// 需要执行符号扩展，规则是将符号位扩展至所需的位数，即符号位为 0 时在开头添加 0
// 至所需位数，符号位为 1 时在开头添加 1 至所需位数， 例如 char: 1000 0000  -->
// short: 1111 1111 1000 0000

inline void sext_8_32(u32 *val) {
  if (*val & 0x80) {
    *val = *val | 0xffffff00;
  }
}
inline void sext_16_32(u32 *val) {
  if (*val & 0x8000) {
    *val = *val | 0xffff0000;
  }
}
inline void sext_8_64(u64 *val) {
  if (*val & 0x80) {
    *val = *val | 0xffffffffffffff00;
  }
}
inline void sext_16_64(u64 *val) {
  if (*val & 0x8000) {
    *val = *val | 0xffffffffffff0000;
  }
}
inline void sext_32_64(u64 *val) {
  if (*val & 0x80000000) {
    *val = *val | 0xffffffff00000000;
  }
}

const u32 ROT_MASK_32 = (CHAR_BIT * sizeof(u32) - 1);
const u32 ROT_MASK_64 = (CHAR_BIT * sizeof(u64) - 1);
// 32 位整型循环左移
inline u32 rotl32(u32 n, u32 c) {
  c &= ROT_MASK_32;
  return (n << c) | (n >> ((-c) & ROT_MASK_32));
}

// 32 位整型循环右移
inline u32 rotr32(u32 n, u32 c) {
  c &= ROT_MASK_32;
  return (n >> c) | (n << ((-c) & ROT_MASK_32));
}

// 64 位整型循环左移
inline u64 rotl64(u64 n, u32 c) {
  c &= ROT_MASK_64;
  return (n << c) | (n >> ((-c) & ROT_MASK_64));
}

// 64 位整型循环右移
inline u64 rotr64(u64 n, u32 c) {
  c &= ROT_MASK_64;
  return (n >> c) | (n << ((-c) & ROT_MASK_64));
}

// 32 位浮点型比较两数之间最大值
inline float wa_fmaxf(float a, float b) {
  float c = fmaxf(a, b);
  if (c == 0 && a == b) {
    return signbit(a) ? b : a;
  }
  return c;
}

// 32 位浮点型比较两数之间最小值
inline float wa_fminf(float a, float b) {
  float c = fminf(a, b);
  if (c == 0 && a == b) {
    return signbit(a) ? a : b;
  }
  return c;
}

// 64 位浮点型比较两数之间最大值
inline double wa_fmax(double a, double b) {
  double c = fmax(a, b);
  if (c == 0 && a == b) {
    return signbit(a) ? b : a;
  }
  return c;
}

// 64 位浮点型比较两数之间最小值
inline double wa_fmin(double a, double b) {
  double c = fmin(a, b);
  if (c == 0 && a == b) {
    return signbit(a) ? a : b;
  }
  return c;
}

inline void memSet(void *s, i32 c, u32 n) {
  u8 *arr = (u8 *)s;
  u8 val = (u8)c;
  for (u32 i = 0; i < n; i++) {
    arr[i] = val;
  }
}

u8 *mmap_file(char *path, int *len) {
  int fd;
  int res;
  struct stat sb;
  u8 *bytes;

  fd = open(path, O_RDONLY);
  if (fd < 0) {
    FATAL("Could not open file '%s'\n", path)
  }

  res = fstat(fd, &sb);
  if (res < 0) {
    FATAL("Could not stat file '%s' (%d)\n", path, res)
  }

  bytes = mmap(0, sb.st_size, PROT_READ, MAP_SHARED, fd, 0);

  // 如果有需要，会将映射的内存大小赋值给参数 len
  if (len) {
    *len = (int)sb.st_size;
  }
  if (bytes == MAP_FAILED) {
    FATAL("Could not mmap file '%s'", path)
  }
  return bytes;
}

char value_str[256];
char *value_repr(Value *v) {
  switch (v->type) {
  case TYPE_I32:
    snprintf(value_str, 255, "%d:i32", v->value.int32);
    break;
  case TYPE_I64:
    snprintf(value_str, 255, "%lld:i64", v->value.int64);
    break;
  case TYPE_F32:
    snprintf(value_str, 255, "%.7f:f32", v->value.f32);
    break;
  case TYPE_F64:
    snprintf(value_str, 255, "%.7lf:f64", v->value.f64);
    break;
  }
  return value_str;
}