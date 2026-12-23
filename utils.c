/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/23 19:15:59 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	str_len(char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	same_str(char *x, char *y)
{
	int	pos;

	pos = 0;
	while (x[pos] && x[pos] == y[pos])
		pos++;
	return (x[pos] == y[pos]);
}

void	fail(t_ctx *c)
{
	free_stack(&c->a);
	free_stack(&c->b);
	write(2, "Error\n", 6);
	exit(1);
}
