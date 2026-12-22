/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:42:31 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 19:10:30 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_index(t_stack *stack)
{
	int		min_index;
	int		min_value;
	int		counter;
	t_node	*current;

	if (!stack || stack->size == 0)
		return (-1);
	min_index = 0;
	min_value = stack->top->content;
	counter = 0;
	current = stack->top;
	while (current != NULL)
	{
		if (current->content < min_value)
		{
			min_value = current->content;
			min_index = counter;
		}
		counter++;
		current = current->next;
	}
	return (min_index);
}

static void	handle_min_using_ra(t_stack *a, t_stack *b, int ra_count)
{
	int	index;

	index = 0;
	while (index < ra_count)
	{
		ra(a);
		index++;
	}
	pb(a, b);
}

static void	handle_min_using_rra(t_stack *a, t_stack *b, int rra_count)
{
	int	index;

	index = 0;
	while (index < rra_count)
	{
		rra(a);
		index++;
	}
	pb(a, b);
}

int	is_sorted(t_stack *stack)
{
	t_node	*current;

	if (!stack || stack->size < 2)
		return (1);
	current = stack->top;
	while (current->next != NULL)
	{
		if (current->content > current->next->content)
			return (0);
		current = current->next;
	}
	return (1);
}

void	simple(t_stack *a, t_stack *b)
{
	int	min_index;
	int	ra_count;
	int	rra_count;

	if (!a || !b || is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		sort_small(a, b);
		return ;
	}
	while (a->size > 1)
	{
		min_index = find_min_index(a);
		ra_count = min_index;
		rra_count = a->size - min_index;
		if (ra_count <= rra_count)
			handle_min_using_ra(a, b, ra_count);
		else
			handle_min_using_rra(a, b, rra_count);
	}
	while (b->size != 0)
		pa(a, b);
}
