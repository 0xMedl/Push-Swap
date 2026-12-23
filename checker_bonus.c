/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:26:49 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 17:52:35 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_operation(char *line)
{
	const char	*ops[11];
	int			i;

	ops[0] = "sa";
	ops[1] = "sb";
	ops[2] = "ss";
	ops[3] = "pa";
	ops[4] = "pb";
	ops[5] = "ra";
	ops[6] = "rb";
	ops[7] = "rr";
	ops[8] = "rra";
	ops[9] = "rrb";
	ops[10] = "rrr";
	i = 0;
	while (i < 11)
	{
		if (same_str(line, (char *)ops[i]))
			return (i);
		i++;
	}
	return (-1);
}

static int	read_line(char *line)
{
	char	current;
	int		len;
	int		bytes_read;

	len = 0;
	bytes_read = read(0, &current, 1);
	while (bytes_read > 0 && current != '\n')
	{
		if (len >= 3)
			return (-1);
		line[len] = current;
		len++;
		bytes_read = read(0, &current, 1);
	}
	line[len] = '\0';
	if (bytes_read < 0 || (bytes_read == 0 && len > 0))
		return (-1);
	if (bytes_read == 0)
		return (0);
	return (1);
}

static void	run_operation(t_ctx *c, int code)
{
	if ((code == 0 || code == 2) && c->a.count > 1)
		swap_top(&c->a);
	if ((code == 1 || code == 2) && c->b.count > 1)
		swap_top(&c->b);
	if (code == 3 && c->b.count > 0)
		push_top(&c->b, &c->a);
	if (code == 4 && c->a.count > 0)
		push_top(&c->a, &c->b);
	if ((code == 5 || code == 7) && c->a.count > 1)
		rotate(&c->a);
	if ((code == 6 || code == 7) && c->b.count > 1)
		rotate(&c->b);
	if ((code == 8 || code == 10) && c->a.count > 1)
		rrotate(&c->a);
	if ((code == 9 || code == 10) && c->b.count > 1)
		rrotate(&c->b);
}

static void	read_and_apply(t_ctx *c)
{
	char	line[4];
	int		status;
	int		code;

	status = read_line(line);
	while (status == 1)
	{
		code = get_operation(line);
		if (code == -1)
			fail(c);
		run_operation(c, code);
		status = read_line(line);
	}
	if (status == -1)
		fail(c);
}

int	main(int argc, char **argv)
{
	t_ctx	c;
	int		i;

	if (argc < 2)
		return (0);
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
	read_and_apply(&c);
	assign_ranks(&c.a);
	if (is_sorted(&c.a) && c.b.count == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(&c.a);
	free_stack(&c.b);
	return (0);
}
