/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:15:47 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/12 16:42:11 by elsalama         ###   ########.fr       */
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

static int push_or_rotate(int nbr, int bit) {
  if (((nbr >> bit) & 1) == 1) // rotate
    return 1;
  return 0; // push to b
}

static void push_everything_back(t_ctx *c) {

  while (c->b.count > 0) {
    do_pa(c);
  }
}
static void traversal(t_ctx *c, int bit) {
  int i;
  int size;

  i = 0;
  size = c->a.count;
  while (i < size) {
    if (push_or_rotate(c->a.top->rank, bit))
      do_ra(c);
    else
      do_pb(c);
    i++;
  }
  push_everything_back(c);
}

void radix_sort(t_ctx *c) {
  int bits_needed = how_many_bits(c->a.count - 1);
  int i = 0;
  while (i < bits_needed) {
    traversal(c, i);
    i++;
  }
}
