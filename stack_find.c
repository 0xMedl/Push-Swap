#include "push_swap.h"

int position_of_rank(t_stack *s, int rank) {
  t_node *curr;
  int step;

  curr = s->top;
  step = 0;
  while (step < s->count) {
    if (curr->rank == rank)
      return (step);
    curr = curr->next;
    step++;
  }
  return (-1);
}
