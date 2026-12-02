#include "push_swap.h"

static void init_ctx(t_ctx *c) {
  c->a.top = NULL;
  c->a.count = 0;
  c->b.top = NULL;
  c->b.count = 0;
}

int main() {
  t_ctx c;
  init_ctx(&c);
}
