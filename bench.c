/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:18 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:37:20 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_bench(t_bench *bench)
{
	int	i;

	bench->total = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		bench->counts[i] = 0;
		i++;
	}
}

void	print_op(t_stack *stack, char *text, int len, t_op op)
{
	write(1, text, len);
	if (stack && stack->bench)
	{
		stack->bench->total++;
		stack->bench->counts[op]++;
	}
}

void	bench_putstr(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	write(2, str, i);
}

void	bench_putnbr(int n)
{
	char	c;

	if (n >= 10)
		bench_putnbr(n / 10);
	c = '0' + n % 10;
	write(2, &c, 1);
}

void	bench_print_counts(t_bench *bench)
{
	const char	*names;
	int			i;

	names = "sa  sb  ss  pa  pb  ra  rb  rr  rra rrb rrr ";
	i = 0;
	while (i < OP_COUNT)
	{
		bench_putstr("[bench] ");
		if (i < OP_RRA)
			write(2, names + i * 4, 2);
		else
			write(2, names + i * 4, 3);
		bench_putstr(": ");
		bench_putnbr(bench->counts[i]);
		bench_putstr("\n");
		i++;
	}
}
