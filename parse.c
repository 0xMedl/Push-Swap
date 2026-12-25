/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/23 17:30:31 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	set_flag(t_ctx *c, char *flag)
{
	if (same_str(flag, "--bench"))
		c->bench = 1;
	else if (same_str(flag, "--simple"))
		c->strategy = SIMPLE;
	else if (same_str(flag, "--medium"))
		c->strategy = MEDIUM;
	else if (same_str(flag, "--complex"))
		c->strategy = COMPLEX;
	else if (same_str(flag, "--adaptive"))
		c->strategy = ADAPTIVE;
	else
		return (0);
	return (1);
}

int	read_sign(char **s)
{
	int	sign;

	sign = 1;
	if (**s == '+' || **s == '-')
	{
		if (**s == '-')
			sign = -1;
		(*s)++;
	}
	return (sign);
}

int	read_number(char **s, int *num)
{
	long	n;
	int		sign;
	int		digits;

	sign = read_sign(s);
	n = 0;
	digits = 0;
	while (**s >= '0' && **s <= '9')
	{
		n = n * 10 + (**s - '0');
		if (n > 2147483648L)
			return (0);
		(*s)++;
		digits++;
	}
	n = n * sign;
	if (digits == 0 || n > 2147483647L || n < -2147483648L)
		return (0);
	*num = (int)n;
	return (1);
}

int	parce_arg(t_ctx *c, char *s)
{
	int	num;
	int	found;

	found = 0;
	while (*s)
	{
		while (*s == ' ' || (*s >= 9 && *s <= 13))
			s++;
		if (*s == '\0')
			break ;
		if (!read_number(&s, &num))
			return (0);
		if (*s != '\0' && !(*s == ' ' || (*s >= 9 && *s <= 13)))
			return (0);
		if (!add_number(c, num))
			return (0);
		found = 1;
	}
	return (found);
}

int	read_args(t_ctx *c, int argc, char **argv)
{
	int	arg;

	arg = 1;
	if (!argv || !argv[arg])
    	return (0);
	while (arg < argc)
	{
		if (argv[arg][0] == '-' && argv[arg][1] == '-')
		{
			if (!set_flag(c, argv[arg]))
				return (0);
		}
		else if (!parce_arg(c, argv[arg]))
			return (0);
		arg++;
	}
	if (argc > 1 && c->a.count == 0)
		return (0);
	return (1);
}
