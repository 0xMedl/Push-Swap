/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// sort just the three lefts in the stack if we have like top = 10 , mid = 8 ,
// bot = 20 we just need to swap top and mid and we got the stack sorted
// we have 5 combs of how the 3 numbers are not sorted
void	sort_three(t_ctx *c)
{
	int	top;
	int	mid;
	int	bot;

	top = c->a.top->rank;
	mid = c->a.top->next->rank;
	bot = c->a.top->prev->rank;
	if (top > mid && mid < bot && top < bot)
		do_sa(c);
	else if (top > mid && mid > bot)
	{
		do_sa(c);
		do_rra(c);
	}
	else if (top > mid && mid < bot)
		do_ra(c);
	else if (top < mid && mid > bot && top < bot)
	{
		do_rra(c);
		do_sa(c);
	}
	else if (top < mid && mid > bot)
		do_rra(c);
}

// this ft sort the left in the the stack a
void	sort_small(t_ctx *c)
{
	if (c->a.count == 2 && c->a.top->rank > c->a.top->next->rank)
		do_sa(c);
	else if (c->a.count == 3)
		sort_three(c);
}
