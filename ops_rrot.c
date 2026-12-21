/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rrot.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	do_rra(t_ctx *c)
{
	rrotate(&c->a);
	c->moves.rra++;
	c->moves.total++;
	write(1, "rra\n", 4);
}

void	do_rrb(t_ctx *c)
{
	rrotate(&c->b);
	c->moves.rrb++;
	c->moves.total++;
	write(1, "rrb\n", 4);
}

void	do_rrr(t_ctx *c)
{
	rrotate(&c->a);
	rrotate(&c->b);
	c->moves.rrr++;
	c->moves.total++;
	write(1, "rrr\n", 4);
}
