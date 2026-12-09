#include "push_swap.h"

// count the window size of the chunk
int window_size(int count) {
  int root;

  root = 1;
 :wq while ((root + 1) * (root + 1) <= count)
    root++;
 return (root + root / 2);
}

void push_to_b(t_ctx *c, int window) {
  int pushed = 0;
  while (c->a.count > 0) {
    if (c->a.top->rank <= pushed + window) {
      do_pb(c);
      if (c->a.top->rank <= pushed && c->a.count > 1)
        do_rb(c);
      pushed++;
    } else {
      do_ra(c);
    }
  }
}

void pull_phase(t_ctx *c) {
  int pushed = 0;
  t_ctx *curr = c->b.top;
  int largest = c->b.top->rank;
  while (c->b.count > 0) {
    while (largest > c->a.top->rank) {
      if (c->b.top->rank > largest)
        do_rb(c);
      else {
        c->b.top->rank = largest;
      }
    }
    do_ra(c);
  }
}

void chunk_sort(t_ctx *c) {
  push_to_b(c, window_size(c->a.count));
  pull_phase(c);
}
