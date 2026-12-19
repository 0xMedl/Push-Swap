/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:26:49 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 11:57:54 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int read_sign(char *s) {
  int sign;

  sign = 1;
  if (*s == '+' || *s == '-') {
    if (*s == '-')
      sign = -1;
    (s)++;
  }
  return (sign);
}

static int	ft_nbr(int *num, char *s)
{
	long n;
	int sign;
	int digits;

	sign = read_sign(s);
	n = 0;
	digits = 0;
	while (*s >= '0' && *s <= '9') {
		n = n * 10 + (*s - '0');
		if (n > 2147483648L)
		return (0);
		(s)++;
		digits++;
	}
	n = n * sign;
	// here we just check for the edge cases if its no number or the number is out
	// of range
	if (digits == 0 || n > 2147483647L || n < -2147483648L)
    	return (0);
  	*num = (int)n;
	return (1);
}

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
	t_node *node;
	if (!ft_initialize(a, b, argv[1]))
	{
		return 0;//error (to be modified later.)
	}
	int i = 2;
	while (i < argc)
	{
		if (!ft_nbr(&nbr, argv[i]))
		{
			return 0;//error
		}
		node = malloc(sizeof(t_node));
		if (!node)
			return (0);
		node->number = nbr;
		node->rank = 0;//rank does not matter here because we're not performing any sorting ops.
		append_node(a, node);
		i++;
	}
}