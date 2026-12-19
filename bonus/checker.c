/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:26:49 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:44:41 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int main(int argc, char **argv)
{
	t_ctx	c;
	int		i;
	
	c.a.top = NULL;
	c.a.count = 0;
	c.b.top = NULL;
	c.b.count = 0;
	i = 1;
	while (i < argc)
	{
		if (!parce_arg(&c, argv[i]))
			fail(&c);
		i++;
	}
	free_stack(&c.a);
	free_stack(&c.b);
	return (0);
}