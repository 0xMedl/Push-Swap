/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate(t_stack *s)
{
	if (s->count > 1)
		s->top = s->top->next;
}

void	rrotate(t_stack *s)
{
	if (s->count > 1)
		s->top = s->top->prev;
}

void	swap_top(t_stack *s)
{
	int	hold;

	if (s->count < 2)
		return ;
	hold = s->top->number;
	s->top->number = s->top->next->number;
	s->top->next->number = hold;
	hold = s->top->rank;
	s->top->rank = s->top->next->rank;
	s->top->next->rank = hold;
}
