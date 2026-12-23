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

void	assign_ranks(t_stack *s)
{
	t_node	*curr;
	t_node	*other;
	int		step;
	int		inner;

	curr = s->top;
	step = 0;
	while (step < s->count)
	{
		curr->rank = 0;
		other = s->top;
		inner = 0;
		while (inner < s->count)
		{
			if (other->number < curr->number)
				curr->rank++;
			other = other->next;
			inner++;
		}
		curr = curr->next;
		step++;
	}
}

static long	count_mistakes(t_stack *s)
{
	t_node	*curr;
	t_node	*other;
	long	mistakes;
	int		step;
	int		inner;

	mistakes = 0;
	curr = s->top;
	step = 0;
	while (step < s->count)
	{
		other = curr->next;
		inner = step + 1;
		while (inner < s->count)
		{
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

double	compute_disorder(t_stack *s)
{
	double	pairs;

	if (s->count < 2)
		return (0.0);
	pairs = (double)s->count * (s->count - 1) / 2.0;
	return ((double)count_mistakes(s) / pairs);
}

int	is_sorted(t_stack *s)
{
	t_node	*curr;
	int		step;

	curr = s->top;
	step = 0;
	while (step < s->count - 1)
	{
		if (curr->rank > curr->next->rank)
			return (0);
		curr = curr->next;
		step++;
	}
	return (1);
}
