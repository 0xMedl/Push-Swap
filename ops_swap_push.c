/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap_push.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// added ft swap the top of stack a and increment the operation and total
void	do_sa(t_ctx *c)
{
	swap_top(&c->a);
	c->moves.sa++;
	c->moves.total++;
	write(1, "sa\n", 3);
}

// added ft that swap the top of stack b and increment the operation and total
void	do_sb(t_ctx *c)
{
	swap_top(&c->b);
	c->moves.sb++;
	c->moves.total++;
	write(1, "sb\n", 3);
}

// added ft that do swap of both top stack and increment it as 1 operation make
// it help full to shrink our operation counter
void	do_ss(t_ctx *c)
{
	swap_top(&c->a);
	swap_top(&c->b);
	c->moves.ss++;
	c->moves.total++;
	write(1, "ss\n", 3);
}

// added ft that push the top of the stack to the other stack { from the stack b
// to the stack a }
void	do_pa(t_ctx *c)
{
	push_top(&c->b, &c->a);
	c->moves.pa++;
	c->moves.total++;
	write(1, "pa\n", 3);
}

// added ft that push the top of the stack to the other stack { from the stack a
// to the stack b }
void	do_pb(t_ctx *c)
{
	push_top(&c->a, &c->b);
	c->moves.pb++;
	c->moves.total++;
	write(1, "pb\n", 3);
}
