/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// ft parse each flag and see if it in the input just check and assign its flag
// that we will work with it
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

// we will use double pointer just to change the real pointer not just the copy
// of it in the ft we just check the sign of the number (passed arguments to the
// program)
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

// read the number just check like atoi check positive negative and store them
// we did change the number using the pointer cuz we need return value 1 or 0 to
// indicate success or failure of the ft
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

// here we parce the passed arguments
// we need ft to add arguments to the stack that passed and was checked by our
// ft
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

// read the arguments and check if its match using helper ft named set flag
int	read_args(t_ctx *c, int argc, char **argv)
{
	int	arg;

	arg = 1;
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
	return (1);
}
