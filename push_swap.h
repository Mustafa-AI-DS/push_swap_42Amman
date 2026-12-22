/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:57:18 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/16 13:50:24 by yjarrar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
# include "libft/libft.h"
# include <unistd.h>
# include <stdlib.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef struct s_bench
{
	int	total;
	int	counts[OP_COUNT];
}	t_bench;

typedef struct s_node
{
	int				content;
	int				rank;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	int		size;
	t_node	*top;
	t_node	*bottom;
	t_bench	*bench;
}	t_stack;

typedef struct s_options
{
	char	*strategy;
	int		bench;
	int		start;
}	t_options;

void	init_stack(t_stack *stack);
t_node	*new_node(int content);
int		add_bottom(t_stack *stack, int content);
void	clear_stack(t_stack *stack);
int		check_validity(int argc, char *argv[], int start);
int		parse_numbers(int argc, char *argv[], int start, t_stack *a);
int		swap(t_stack *stack);
void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
int		pa(t_stack *a, t_stack *b);
int		pb(t_stack *a, t_stack *b);
int		rotate(t_stack *stack);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
int		reverse_rotate(t_stack *stack);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);
void	simple(t_stack *a, t_stack *b);
void	sort_small(t_stack *a, t_stack *b);
void	assign_ranks(t_stack *a);
void	medium(t_stack *a, t_stack *b);
int		get_chunk_size(int size);
int		find_nearest_chunk_index(t_stack *a, int start, int end);
int		find_max_chunk_index(t_stack *b);
int		is_sorted(t_stack *stack);
int		get_max_bits(t_stack *a);
void	complex(t_stack *a, t_stack *b);
double	compute_disorder(t_stack *a);
void	adaptive(t_stack *a, t_stack *b, double disorder);
void	init_bench(t_bench *bench);
void	print_op(t_stack *stack, char *text, int len, t_op op);
void	bench_putstr(const char *str);
void	bench_putnbr(int n);
void	bench_print_counts(t_bench *bench);
void	bench_report(t_bench *bench, char *flag, double disorder);
void	run_sort(t_stack *a, t_stack *b, t_options *options);
void	sort_by_strategy(t_stack *a, t_stack *b,
			char *strategy, double disorder);
#endif
