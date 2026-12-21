/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// completing sorting of simple done when we found the small number in the stack
// a we push it to stack b till we have just 3 left in stack a so we sort these
// with some operations in sort_small and when its sorted we do push to a again
// we will have everything sorted
void	simple_sort(t_ctx *c)
{
	int	want;

	want = 0;
	while (c->a.count > 3)
	{
		bring_to_top_a(c, position_of_rank(&c->a, want));
		do_pb(c);
		want++;
	}
	sort_small(c);
	while (c->b.count > 0)
		do_pa(c);
}
