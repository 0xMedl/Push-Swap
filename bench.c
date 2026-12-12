#include "push_swap.h"

void print_summary(t_ctx *c) {
  put_str(2, "[bench] disorder:  ");
  put_percent(2, c->disorder);
  put_str(2, "[bench] strategy:  ");
  put_str(2, c->name);
  put_str(2, " / ");
  put_str(2, c->big_o);
}

void print_bench(t_ctx *c) { print_summary(c); }
