/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:39:41 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 19:56:12 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_chunk_size(int size)
{
	int	number;

	number = 0;
	while (number <= size)
	{
		if ((long long)number * number >= size)
			return (number);
		number++;
	}
	return (0);
}

int	find_nearest_chunk_index(t_stack *a, int start, int end)
{
	t_node	*front;
	t_node	*back;
	int		index;

	if (!a || !a->top)
		return (-1);
	front = a->top;
	back = a->bottom;
	index = 0;
	while (index <= a->size / 2)
	{
		if (front->rank >= start && front->rank <= end)
			return (index);
		if (back->rank >= start && back->rank <= end)
			return (a->size - index - 1);
		front = front->next;
		back = back->prev;
		index++;
	}
	return (-1);
}

int	find_max_chunk_index(t_stack *b)
{
	int	max_rank;

	if (!b || b->size == 0)
		return (-1);
	max_rank = b->size - 1;
	return (find_nearest_chunk_index(b, max_rank, max_rank));
}
