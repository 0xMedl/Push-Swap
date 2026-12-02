#include "push_swap.h"

static init_moves(t_moves *m) {
  m->sa = 0;
  m->sb = 0;
  m->ss = 0;
  m->pa = 0;
  m->pb = 0;
  m->ra = 0;
  m->rb = 0;
  m->rr = 0;
  m->rra = 0;
  m->rrb = 0;
  m->rrr = 0;
  m->total = 0;
}

static void init_ctx(t_ctx *c) {
  c->a.top = NULL;
  c->a.count = 0;
  c->b.top = NULL;
  c->b.count = 0;
  init_moves(&c->moves);
}

int main() {
  t_ctx c;
  init_ctx(&c);
}
