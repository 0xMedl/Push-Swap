/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves_to.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring_to_top_a(t_ctx *c, int pos)
{
	int	distance;

	distance = c->a.count - pos;
	if (pos <= distance)
	{
		while (pos > 0)
		{
			do_ra(c);
			pos--;
		}
	}
	else
	{
		while (distance > 0)
		{
			do_rra(c);
			distance--;
		}
	}
}

void	bring_to_top_b(t_ctx *c, int pos)
{
	int	distance;

	distance = c->b.count - pos;
	if (pos <= distance)
	{
		while (pos > 0)
		{
			do_rb(c);
			pos--;
		}
	}
	else
	{
		while (distance > 0)
		{
			do_rrb(c);
			distance--;
		}
	}
}
