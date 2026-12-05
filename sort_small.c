#include "push_swap.h"

// this ft sort the left in the the stack a
void sort_small(t_ctx *c) {
  if (c->a.count == 2 && c->a.top->rank > c->a.top->next->rank)
    do_sa(c);
}
