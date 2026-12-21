/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

void	print_partone(t_ctx *c)
{
	put_str(2, "\n[bench] sa:  ");
	put_nbr(2, c->moves.sa);
	put_str(2, "  sb:  ");
	put_nbr(2, c->moves.sb);
	put_str(2, "  ss:  ");
	put_nbr(2, c->moves.ss);
	put_str(2, "  pa:  ");
	put_nbr(2, c->moves.pa);
	put_str(2, "  pb:  ");
	put_nbr(2, c->moves.pb);
}

void	print_parttwo(t_ctx *c)
{
	put_str(2, "\n[bench] ra:  ");
	put_nbr(2, c->moves.ra);
	put_str(2, "  rb:  ");
	put_nbr(2, c->moves.rb);
	put_str(2, "  rr:  ");
	put_nbr(2, c->moves.rr);
	put_str(2, "  rra:  ");
	put_nbr(2, c->moves.rra);
	put_str(2, "  rrb:  ");
	put_nbr(2, c->moves.rrb);
	put_str(2, "  rrr:  ");
	put_nbr(2, c->moves.rrr);
}

void	print_summary(t_ctx *c)
{
	put_str(2, "[bench] disorder:  ");
	put_percent(2, c->disorder);
	put_str(2, "[bench] strategy:  ");
	put_str(2, c->name);
	put_str(2, " / ");
	put_str(2, c->big_o);
	put_str(2, "\n[bench] total_ops:  ");
	put_nbr(2, c->moves.total);
}

void	print_bench(t_ctx *c)
{
	print_summary(c);
	print_partone(c);
	print_parttwo(c);
	write(2, "\n", 1);
}
