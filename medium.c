/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:39:30 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/16 13:39:37 by yjarrar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_nearest_chunk_node(t_stack *a, t_stack *b, int index)
{
	int	counter;

	counter = 0;
	if (index <= a->size / 2)
	{
		while (counter < index)
		{
			ra(a);
			counter++;
		}
	}
	else
	{
		while (counter < a->size - index)
		{
			rra(a);
			counter++;
		}
	}
	pb(a, b);
}

static void	push_chunks(t_stack *a, t_stack *b, int chunk_size)
{
	int	start;
	int	end;
	int	index;

	if (!a || !b || chunk_size <= 0)
		return ;
	start = 0;
	end = chunk_size - 1;
	while (a->size != 0)
	{
		index = find_nearest_chunk_index(a, start, end);
		if (index != -1)
			push_nearest_chunk_node(a, b, index);
		else
		{
			start = end + 1;
			end = start + chunk_size - 1;
		}
	}
}

static void	restore_chunks(t_stack *a, t_stack *b)
{
	int	index;
	int	moves;

	while (b->size > 0)
	{
		index = find_max_chunk_index(b);
		if (index <= b->size / 2)
		{
			while (index > 0)
			{
				rb(b);
				index--;
			}
		}
		else
		{
			moves = b->size - index;
			while (moves > 0)
			{
				rrb(b);
				moves--;
			}
		}
		pa(a, b);
	}
}

void	medium(t_stack *a, t_stack *b)
{
	int	chunk_size;

	if (!a || !b || a->size < 2 || is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		sort_small(a, b);
		return ;
	}
	chunk_size = get_chunk_size(a->size);
	push_chunks(a, b, chunk_size);
	restore_chunks(a, b);
}
