/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:41:45 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 17:46:25 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	reverse_rotate(t_stack *stack)
{
	t_node	*prev_bot;

	if (!stack || stack->size < 2)
		return (0);
	prev_bot = stack->bottom;
	stack->bottom = prev_bot->prev;
	stack->bottom->next = NULL;
	prev_bot->next = stack->top;
	prev_bot->prev = NULL;
	stack->top->prev = prev_bot;
	stack->top = prev_bot;
	return (1);
}

void	rra(t_stack *a)
{
	if (reverse_rotate(a))
		print_op(a, "rra\n", 4, OP_RRA);
}

void	rrb(t_stack *b)
{
	if (reverse_rotate(b))
		print_op(b, "rrb\n", 4, OP_RRB);
}

void	rrr(t_stack *a, t_stack *b)
{
	int	result_a;
	int	result_b;

	result_a = reverse_rotate(a);
	result_b = reverse_rotate(b);
	if (result_a || result_b)
		print_op(a, "rrr\n", 4, OP_RRR);
}
