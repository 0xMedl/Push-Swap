/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:15:47 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/12 16:20:21 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
                                        -------sort by ranks represented as
bits.------- for every i-th bit for all ranks: 1- look at the digit on the bit.
If 0: => push to B, otherwise: rotate down 2- push everything back to A sorted
at the i-th bit 3- go to the next bit.
*/
static int how_many_bits(int nbr) {
  int ret = 0;
  while (nbr > 0) {
    nbr /= 2;
    ret++;
  }
  return (ret);
}
static int max_rank(t_stack a) {
  int max;
  int i;
  t_node *l;

  i = 0;
  max = 0;
  l = a.top;
  while (i < a.count) {
    if (l->rank > max) {
      max = l->rank;
    }
    l = l->next;
    i++;
  }
  return (max);
}

static int push_or_rotate(int nbr, int bit) {
  if (((nbr >> bit) & 1) == 1) // rotate
    return 1;
  return 0; // push to b
}

static void push_everything_back(t_ctx *c) {
  int i;

  i = 0;
  while (i < c->b.count) {
    do_pa(c);
    i++;
  }
}
static void traversal(t_ctx *c, int bit) {
  int i;

  i = 0;
  while (i < c->a.count) {
    if (push_or_rotate(c->a.top->rank, bit))
      do_ra(c);
    else
      do_pb(c);
    i++;
  }
  push_everything_back(c);
}

void radix_sort(t_ctx *c) {
  int max = max_rank(c->a); // max rank in c->a.
  int bits_needed = how_many_bits(max);
  int i = 0;
  while (i < bits_needed) {
    traversal(c, i);
    i++;
  }
}
