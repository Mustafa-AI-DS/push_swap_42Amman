/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:42:31 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 19:10:30 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack *a)
{
	int	first;
	int	second;
	int	third;

	first = a->top->content;
	second = a->top->next->content;
	third = a->bottom->content;
	if (first > second && first > third)
		ra(a);
	else if (second > first && second > third)
		rra(a);
	if (a->top->content > a->top->next->content)
		sa(a);
}

static int	min_position(t_stack *a)
{
	t_node	*node;
	int		min;
	int		index;
	int		position;

	node = a->top;
	min = node->content;
	index = 0;
	position = 0;
	while (node)
	{
		if (node->content < min)
		{
			min = node->content;
			position = index;
		}
		index++;
		node = node->next;
	}
	return (position);
}

static void	push_min(t_stack *a, t_stack *b)
{
	int	index;
	int	moves;

	index = min_position(a);
	if (index <= a->size / 2)
	{
		while (index > 0)
		{
			ra(a);
			index--;
		}
	}
	else
	{
		moves = a->size - index;
		while (moves > 0)
		{
			rra(a);
			moves--;
		}
	}
	pb(a, b);
}

void	sort_small(t_stack *a, t_stack *b)
{
	if (is_sorted(a))
		return ;
	if (a->size == 2)
	{
		sa(a);
		return ;
	}
	while (a->size > 3)
		push_min(a, b);
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}
