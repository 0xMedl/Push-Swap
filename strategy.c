/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	choose_method(t_ctx *c)
{
	c->method = c->strategy;
	if (c->strategy != ADAPTIVE)
		return ;
	if (c->a.count <= 5 || c->disorder < 0.2)
		c->method = SIMPLE;
	else if (c->disorder < 0.5)
		c->method = MEDIUM;
	else
		c->method = COMPLEX;
}

void	set_labels(t_ctx *c)
{
	c->name = "Adaptive";
	if (c->strategy == SIMPLE)
		c->name = "simple";
	else if (c->strategy == MEDIUM)
		c->name = "Medium";
	else if (c->strategy == COMPLEX)
		c->name = "Complex";
	c->big_o = "O(n log n)";
	if (c->method == SIMPLE)
		c->big_o = "O(n^2)";
	else if (c->method == MEDIUM)
		c->big_o = "O(n\xe2\x88\x9an)";
}

void	run_method(t_ctx *c)
{
	if (c->method == SIMPLE)
		simple_sort(c);
	else if (c->method == MEDIUM)
		chunk_sort(c);
	else if (c->method == COMPLEX)
		radix_sort(c);
}
