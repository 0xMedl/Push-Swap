#include "push_swap.h"

void simple_sort(t_ctx *c) {
  int want;

  want = 0;
  while (c->a.count > 3) {
    bring_to_top_a(c, position_of_rank(c->a, want));
    want++;
  }
}
