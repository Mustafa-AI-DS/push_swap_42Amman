/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_report.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:51 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:37:55 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*chosen_strategy(char *flag, double disorder)
{
	if (!ft_strcmp(flag, "--simple"))
		return ("simple");
	if (!ft_strcmp(flag, "--medium"))
		return ("medium");
	if (!ft_strcmp(flag, "--complex"))
		return ("complex");
	if (disorder < 0.2)
		return ("simple");
	if (disorder < 0.5)
		return ("medium");
	return ("complex");
}

static void	print_disorder(double disorder)
{
	int	percent;

	percent = (int)(disorder * 10000.0 + 0.5);
	bench_putstr("[bench] disorder: ");
	bench_putnbr(percent / 100);
	bench_putstr(".");
	if (percent % 100 < 10)
		bench_putstr("0");
	bench_putnbr(percent % 100);
	bench_putstr("%\n");
}

static void	print_strategy(char *flag, double disorder)
{
	char	*chosen;

	chosen = chosen_strategy(flag, disorder);
	bench_putstr("[bench] strategy: ");
	if (!ft_strcmp(flag, "--adaptive"))
		bench_putstr("adaptive -> ");
	bench_putstr(chosen);
	if (!ft_strcmp(chosen, "simple"))
		bench_putstr(" (O(n^2))\n");
	else if (!ft_strcmp(chosen, "medium"))
		bench_putstr(" (O(n sqrt(n)))\n");
	else
		bench_putstr(" (O(n log n))\n");
}

void	bench_report(t_bench *bench, char *flag, double disorder)
{
	print_disorder(disorder);
	print_strategy(flag, disorder);
	bench_putstr("[bench] total operations: ");
	bench_putnbr(bench->total);
	bench_putstr("\n");
	bench_print_counts(bench);
}
