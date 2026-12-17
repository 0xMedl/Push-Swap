#include "push_swap.h"

void do_rra(t_ctx *c) {
  rrotate(&c->a);
  c->moves.rra++;
  c->moves.total++;
  write(1, "rra\n", 4);
}

void do_rrb(t_ctx *c) {
  rrotate(&c->b);
  c->moves.rrb++;
  c->moves.total++;
  write(1, "rrb\n", 4);
}

void do_rrr(t_ctx *c) {
  rrotate(&c->a);
  rrotate(&c->b);
  c->moves.rrr++;
  c->moves.total++;
  write(1, "rrr\n", 4);
}
