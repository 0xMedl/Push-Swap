/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:30:10 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/08 14:07:59 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

<<<<<<< HEAD
// count the window size of the chunk
int window_size(int count) {
  int root;
=======
int	window_size(int size, double  c)
{
	int	root;
>>>>>>> refs/remotes/origin/main

	root = 1;
	while ((root + 1) * (root + 1) <= size)
		root++;
	return (c * root);
}
<<<<<<< HEAD
void push_to_b(t_ctx *c, int window) {
  int pushed = 0;
  i = window;
  while (c->a.count > 0) {
    if (c->a.top->rank < i)
      do_pb(c);
    pushed++;
    if (pushed == window)
      i += window;
    else {
      do_ra(c);
    }
  }
}
=======
/*
Phase 1:
	1- Suppose we have a stack of size n, and window size of size k
	2- look at top(A), if top(A) in w, push to B, the substract 1 from the size left. Otherwise, rotate to bottom of A.
Phase 2:
	1- Because the chunks in B are now sorted in descending order, you want to set your desired rank as the highest.
	2- let the desired rank be r = n - 1.
	3- calculate the distance from r to the top, decide which ops you should use.
	4- Push to top, then to A.
*/
void	seek_and_destroy(t_ctx ctxt, int min, int max)
{
  int n;
  int w;
  int desired_rank;
  int remainder;//suppose the we have n = 10, then w = 4 => we'll get two items left.

  n = ctxt.a.count;
  w = window_size(n, 3/2);
  remainder = n % w;
  //phase 1;
}
/*
while (k<= size)

	seek_and_destroy(t_stack *a,  t_stack *b , k + w, k + w)
	k += w
*/
int main()
{
  int l = window_size(10, 1.5);
  printf("%d\n", l);
  return (0);
}
>>>>>>> refs/remotes/origin/main
