/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:38:23 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:38:27 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_max_bits(t_stack *a)
{
	int	max_rank;
	int	bits;

	if (!a || a->size < 2)
		return (0);
	max_rank = a->size - 1;
	bits = 0;
	while (max_rank > 0)
	{
		max_rank = max_rank / 2;
		bits++;
	}
	return (bits);
}

static void	radix_a(t_stack *a, t_stack *b, int bit)
{
	int	size;

	size = a->size;
	while (size > 0)
	{
		if (((a->top->rank >> bit) & 1) == 0)
			pb(a, b);
		else
			ra(a);
		size--;
	}
}

static void	prepare_b(t_stack *a, t_stack *b, int bit)
{
	int	size;

	size = b->size;
	while (size > 0)
	{
		if (((b->top->rank >> bit) & 1) == 1)
			pa(a, b);
		else
			rb(b);
		size--;
	}
}

void	complex(t_stack *a, t_stack *b)
{
	int	bit;
	int	max_bits;

	if (!a || !b || a->size < 2 || is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		sort_small(a, b);
		return ;
	}
	max_bits = get_max_bits(a);
	bit = 0;
	while (bit < max_bits)
	{
		radix_a(a, b, bit);
		bit++;
		if (bit < max_bits)
			prepare_b(a, b, bit);
	}
	while (b->size > 0)
		pa(a, b);
}
