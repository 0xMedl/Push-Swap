/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 17:52:35 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// added strlen
int	str_len(char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

// check if the string is matching the other string we will need it to check if
// the user pass the same flag as we have in the subject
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
