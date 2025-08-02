#include "mem.h"
#include "module.h"
#include "utils.h"
#include <stdio.h>

void init_expander(SmartExpander *expander, MemoryPool *pool,
                   int initial_factor, int base_growth) {
  expander->max_size = pool->max_size;
  expander->cur_size = pool->cur_size;
  expander->growth_factor = initial_factor;
  expander->base_growth = base_growth;
  expander->last_growth = pool->cur_size;
  expander->available = expander->max_size - expander->cur_size;
}

inline void adjust_growth_factor(SmartExpander *expander, u32 proposed) {
  // INFO("adjust_growth_factor: cmp %d %d\n", proposed,
  //      expander->base_growth * expander->growth_factor / 100)
  if (proposed < (expander->base_growth * expander->growth_factor / 150)) {
    expander->growth_factor = 90 * expander->growth_factor / 100;
  } else {
    expander->growth_factor = 170 * expander->growth_factor / 100;
  }

  expander->available = expander->max_size - expander->cur_size;
  // u32 space_ratio = 50 + 50 * expander->available / expander->max_size;

  // expander->growth_factor = (space_ratio * expander->growth_factor / 100);
  // 设置因子范围
  DEBUG("adjust_growth_factor: space_ratio = %d growth_factor = %d\n",
        space_ratio, expander->growth_factor);

  expander->growth_factor = MAX(expander->growth_factor, 100);
  expander->growth_factor = MIN(expander->growth_factor, 500);
}

u32 __calculate_grow(SmartExpander *expander, u32 requested) {
  DEBUG("requested = %d\n", requested);
  u32 proposed = 0;
  if (requested > 0) {
    if (requested <= expander->base_growth * expander->growth_factor / 50) {
      proposed = (requested * expander->growth_factor / 100);
    } else {
      proposed =
          requested + (expander->base_growth * expander->growth_factor / 50);
    }
    proposed = MAX(proposed, requested);
    proposed = MIN(proposed, expander->available);
    expander->cur_size += proposed;
  }
  adjust_growth_factor(expander, proposed);
  return proposed;
}