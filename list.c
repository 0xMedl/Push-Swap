/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	append_node(t_stack *s, t_node *node)
{
	t_node	*tail;

	if (s->count == 0)
	{
		s->top = node;
		node->next = node;
		node->prev = node;
	}
	else
	{
		tail = s->top->prev;
		node->prev = tail;
		node->next = s->top;
		tail->next = node;
		s->top->prev = node;
	}
	s->count++;
}

// this ft helps us add the number to our stack; we need steps to stop at the
// last node cuz we worked with circular doubly linked list where the last node
// points to the first one if we do != NULL it will loop forever -_-
int	add_number(t_ctx *c, int num)
{
	t_node	*node;
	t_node	*curr;
	int		steps;

	curr = c->a.top;
	steps = 0;
	while (steps < c->a.count)
	{
		if (curr->number == num)
			return (0);
		curr = curr->next;
		steps++;
	}
	node = malloc(sizeof(t_node));
	if (!node)
		return (0);
	node->number = num;
	node->rank = 0;
	append_node(&c->a, node);
	return (1);
}

// added function that frees the stack if any error happened
// again we use count because it is a circular linked list
void	free_stack(t_stack *s)
{
	t_node	*curr;
	t_node	*after;
	int		step;

	curr = s->top;
	step = 0;
	while (step < s->count)
	{
		after = curr->next;
		free(curr);
		curr = after;
		step++;
	}
	s->top = NULL;
	s->count = 0;
}
