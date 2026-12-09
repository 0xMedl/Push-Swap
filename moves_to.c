#include "push_swap.h"

void bring_to_top_a(t_ctx *c, int pos) {
  int down;

  down = c->a.count - pos;
  if (pos <= down) {
    while (pos > 0) {
      do_ra(c);
      pos--;
    }
  } else {
    while (down > 0) {
      do_rra(c);
      down--;
    }
  }
}

void bring_to_top_b(t_ctx *c, int pos) {
  int down;

  down = c->b.count - pos;

  if (pos <= down) {
    while (pos > 0) {
      do_rb(c);
      pos--;
    }
  } else {
    while (down > 0) {
      do_rrb(c);
      down--;
    }
  }
}
