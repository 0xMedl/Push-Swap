#include "push_swap.h"

void do_sa(t_ctx *c) {
  swap_top(&c->a);
  c->moves.sa++;
  c->moves.total++;
  write(1, "sa\n", 3);
}

void do_sb(t_ctx *c) {
  swap_top(&c->b);
  c->moves.sb++;
  c->moves.total++;
  write(1, "sb\n", 3);
}

void do_ss(t_ctx *c) {
  swap_top(&c->a);
  swap_top(&c->b);
  c->moves.ss++;
  c->moves.total++;
  write(1, "ss\n", 3);
}

void do_pa(t_ctx *c) {
  push_top(t_ctx->b, t_ctx->a);
  c->moves.pa++;
  c->moves.total++;
  write(1, "pa\n", 3);
}
