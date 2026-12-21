/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rot.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	do_ra(t_ctx *c)
{
	rotate(&c->a);
	c->moves.ra++;
	c->moves.total++;
	write(1, "ra\n", 3);
}

void	do_rb(t_ctx *c)
{
	rotate(&c->b);
	c->moves.rb++;
	c->moves.total++;
	write(1, "rb\n", 3);
}

void	do_rr(t_ctx *c)
{
	rotate(&c->a);
	rotate(&c->b);
	c->moves.rr++;
	c->moves.total++;
	write(1, "rr\n", 3);
}
