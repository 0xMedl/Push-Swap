/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   out.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

void	put_str(int fd, char *s)
{
	write(fd, s, str_len(s));
}

void	put_nbr(int fd, int n)
{
	char	digit;

	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
		put_nbr(fd, n / 10);
	digit = '0' + n % 10;
	write(fd, &digit, 1);
}

void	put_percent(int fd, double disorder)
{
	int	left;

	left = (int)(disorder * 10000.0 + 0.5);
	put_nbr(fd, left / 100);
	put_str(fd, ".");
	if (left % 100 < 10)
		put_str(fd, "0");
	put_nbr(fd, left % 100);
	put_str(fd, "%\n");
}
