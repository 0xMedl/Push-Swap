/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 13:19:57 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/06 13:20:03 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void init_moves(t_moves *m) {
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
  c->disorder = 0.0;
  c->name = "Adaptive";    // added adaptive for the default one if the user did
                           // not enter any flag
  c->big_o = "O(n log n)"; // big o what the complexity of the method we will
                           // use for sorting
  c->bench = 0;
  c->strategy = ADAPTIVE;
  c->method = ADAPTIVE;
}
static void fail(t_ctx *c) {
  free_stack(&c->a); // free stack if there any error
  free_stack(&c->b);
  write(2, "Error\n", 6); // print error to indicat errors
  exit(1); // exit ft terminat the proccess of this program without needed to
           // return 0 in the main ft as subject required
}

int main(int argc, char **argv) {
  t_ctx c;
  init_ctx(&c);
  if (!read_args(&c, argc, argv))
    fail(&c);
  if (c.a.count > 0) {
    assign_ranks(&c.a);
    c.disorder = compute_disorder(&c.a);
    choose_method(&c);
    set_labels(&c);
    if (!is_sorted(&c.a))
      run_method(&c);
    if (c.bench)
      print_bench(&c);
  }
  free_stack(&c.a);
  free_stack(&c.b);
  return 0;
}
