/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:42:12 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:42:16 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_sort(t_stack *a, t_stack *b, t_options *options)
{
	t_bench	bench;
	double	disorder;

	disorder = compute_disorder(a);
	assign_ranks(a);
	if (options->bench)
	{
		init_bench(&bench);
		a->bench = &bench;
		b->bench = &bench;
	}
	sort_by_strategy(a, b, options->strategy, disorder);
	if (options->bench)
		bench_report(&bench, options->strategy, disorder);
	a->bench = NULL;
	b->bench = NULL;
}
