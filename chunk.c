#include "push_swap.h"

// count the window size of the chunk
int window_size(int count) {
  int root;

  root = 1;
  while ((root + 1) * (root + 1) <= count)
    root++;
  return (root + root / 2);
}
void push_to_b(t_ctx *c, int window) {
  int pushed = 0;
  i = window;
  while (c->a.count > 0) {
    if (c->a.top->rank < i)
      do_pb(c);
    pushed++;
    if (pushed == window)
      i += window;
    else {
      do_ra(c);
    }
  }
}
