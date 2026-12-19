/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:26:49 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 11:38:13 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	ft_initialize(t_stack *a, t_stack *b, char *s)
{
	int	nbr;
	if (!ft_nbr(&nbr, s))
	{
		return 0;//error
	}
	a->top = nbr;
	a->count += 1;
	b->top = NULL; 
	b->count = 0;
	return 1;
}

int main(int argc, char **argv)
{
	int	nbr;
	t_stack	*a;
	t_stack	*b;
	if (!ft_initialize(a, b, argv[1]))
	{
		
	}
	int i = 2;
	while (i < argc)
	{
		if (!ft_nbr(&nbr, argv[i]))
		{
			return 0;//error
		}
		
		i++;
	}
}