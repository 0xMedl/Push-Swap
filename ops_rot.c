#include "push_swap.h"

void do_ra(t_ctx *c) {
  rotate(&c->a);
  c->moves.ra++;
  c->moves.total++;
  write(1, "ra\n", 3);
}

void do_rb(t_ctx *c) {
  rotate(&c->b);
  c->moves.rb++;
  c->moves.total++;
  write(1, "rb\n", 3);
}

void do_rr(t_ctx *c) {
  rotate(&c->a);
  rotate(&c->b);
  c->moves.rr++;
  c->moves.total++;
  write(1, "rr\n", 3);
}
