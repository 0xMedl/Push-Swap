/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// count the window size of the chunk
static int	window_size(int count)
{
	int	root;

	root = 1;
	while ((root + 1) * (root + 1) <= count)
		root++;
	return (root + root / 2);
}

static void	push_to_b(t_ctx *c, int window)
{
	int	pushed;

	pushed = 0;
	while (c->a.count > 0)
	{
		if (c->a.top->rank <= pushed + window)
		{
			do_pb(c);
			if (c->b.count > 1 && c->b.top->rank <= pushed)
				do_rb(c);
			pushed++;
		}
		else
			do_ra(c);
	}
}

static void	pull_phase(t_ctx *c)
{
	while (c->b.count > 0)
	{
		bring_to_top_b(c, position_of_rank(&c->b, c->b.count - 1));
		do_pa(c);
	}
}

void	chunk_sort(t_ctx *c)
{
	push_to_b(c, window_size(c->a.count));
	pull_phase(c);
}
