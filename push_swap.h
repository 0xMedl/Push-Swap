/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elsalama <elsalama@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 12:53:56 by elsalama          #+#    #+#             */
/*   Updated: 2026/12/19 12:40:48 by elsalama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

# define ADAPTIVE 0
# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3

typedef struct s_node
{
	int				number;
	int				rank;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		count;
}	t_stack;

typedef struct s_moves
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
	int	total;
}	t_moves;

typedef struct s_ctx
{
	t_stack	a;
	t_stack	b;
	t_moves	moves;
	double	disorder;
	char	*name;
	char	*big_o;
	int		bench;
	int		strategy;
	int		method;
}	t_ctx;

int		add_number(t_ctx *c, int num);
void	free_stack(t_stack *s);
int		read_args(t_ctx *c, int argc, char **argv);
void	rotate(t_stack *s);
void	rrotate(t_stack *s);
void	swap_top(t_stack *s);
void	push_top(t_stack *from, t_stack *to);
void	do_sa(t_ctx *c);
void	do_sb(t_ctx *c);
void	do_ss(t_ctx *c);
void	do_pa(t_ctx *c);
void	do_pb(t_ctx *c);
void	do_ra(t_ctx *c);
void	do_rb(t_ctx *c);
void	do_rr(t_ctx *c);
void	do_rra(t_ctx *c);
void	do_rrb(t_ctx *c);
void	do_rrr(t_ctx *c);
void	assign_ranks(t_stack *s);
double	compute_disorder(t_stack *s);
int		is_sorted(t_stack *s);
int		position_of_rank(t_stack *s, int rank);
void	bring_to_top_a(t_ctx *c, int pos);
void	bring_to_top_b(t_ctx *c, int pos);
int		same_str(char *x, char *y);
int		str_len(char *s);
void	put_str(int fd, char *s);
void	radix_sort(t_ctx *c);
void	put_nbr(int fd, int n);
void	put_percent(int fd, double pct);
void	print_bench(t_ctx *c);
void	choose_method(t_ctx *c);
void	set_labels(t_ctx *c);
void	run_method(t_ctx *c);
void	simple_sort(t_ctx *c);
void	chunk_sort(t_ctx *c);
void	sort_three(t_ctx *c);
void	sort_small(t_ctx *c);
void	append_node(t_stack *s, t_node *node);
void	print_summary(t_ctx *c);
void	fail(t_ctx *c);
int		read_number(char **s, int *num);
int		read_sign(char **s);
int		parce_arg(t_ctx *c, char *s);

#endif
