/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 13:18:28 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/06 13:19:04 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// this ft assign ranks to every number we compare every number by all the other
// numbers in the list we start from the top of the list every time in out inner
// loop like we have { 8, -33, 1000 } ranks will assign this { 1, 0, 2 }
void assign_ranks(t_stack *s) {
  t_node *curr;
  t_node *other;
  int step;
  int inner;

  curr = s->top;
  step = 0;
  while (step < s->count) {
    curr->rank = 0;
    other = s->top;
    inner = 0;
    while (inner < s->count) {
      if (other->number < curr->number)
        curr->rank++;
      other = other->next;
      inner++;
    }
    curr = curr->next;
    step++;
  }
}

// this ft compute mistakes check every number in our stack and see if any one
// smalled than it and add + 1t our returned
static long count_mistakes(t_stack *s) {
  t_node *curr;
  t_node *other;
  long mistakes;
  int step;
  int inner;

  mistakes = 0;
  curr = s->top;
  step = 0;

  while (step < s->count) {
    other = curr->next;
    inner = step + 1;
    while (inner < s->count) {
      if (curr->rank > other->rank)
        mistakes++;
      other = other->next;
      inner++;
    }
    curr = curr->next;
    step++;
  }
  return (mistakes);
}

// this ft compute disorder 1 is the stack fully reversed 0.5 partially reversed
// 0 is sorted  we use mistakes and we dived it by our pairs we have like every
// one with the other the formula is ({count * count - 1} / 2)

double compute_disorder(t_stack *s) {
  double pairs;

  if (s->count < 2)
    return (0.0);
  pairs = (double)s->count * (s->count - 1) / 2.0;
  return ((double)count_mistakes(s) / pairs);
}

// ft for checking is the passed number is sorted if it sorted we need to sort
// it

int is_sorted(t_stack *s) {
  t_node *curr;
  int step;

  curr = s->top;
  step = 0;
  while (step < s->count - 1) {
    if (curr->rank > curr->next->rank)
      return (0);
    curr = curr->next;
    step++;
  }
  return (1);
}
