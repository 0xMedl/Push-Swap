/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_push.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// when we want to push the top of a stack to other stack from a to v we need to
// detach the node from the top of stack a and attach it to top of stack b
static t_node	*detach_to(t_stack *s)
{
	t_node	*node;

	node = s->top;
	if (s->count == 1)
		s->top = NULL;
	else
	{
		node->prev->next = node->next;
		node->next->prev = node->prev;
		s->top = node->next;
	}
	s->count--;
	return (node);
}

// attach to the stack
static void	attach_to(t_stack *s, t_node *node)
{
	if (s->count == 0)
	{
		node->next = node;
		node->prev = node;
	}
	else
	{
		node->next = s->top;
		node->prev = s->top->prev;
		s->top->prev->next = node;
		s->top->prev = node;
	}
	s->top = node;
	s->count++;
}

// main push a and push b ft
void	push_top(t_stack *from, t_stack *to)
{
	if (from->count == 0)
		return ;
	attach_to(to, detach_to(from));
}
