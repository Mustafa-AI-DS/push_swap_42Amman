/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:41:59 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 19:54:28 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	rotate(t_stack *stack)
{
	t_node	*prev_top;

	if (!stack || stack->size < 2)
		return (0);
	prev_top = stack->top;
	stack->top = prev_top->next;
	stack->top->prev = NULL;
	prev_top->prev = stack->bottom;
	prev_top->next = NULL;
	stack->bottom->next = prev_top;
	stack->bottom = prev_top;
	return (1);
}

void	ra(t_stack *a)
{
	if (rotate(a))
		print_op(a, "ra\n", 3, OP_RA);
}

void	rb(t_stack *b)
{
	if (rotate(b))
		print_op(b, "rb\n", 3, OP_RB);
}

void	rr(t_stack *a, t_stack *b)
{
	int	result_a;
	int	result_b;

	result_a = rotate(a);
	result_b = rotate(b);
	if (result_a || result_b)
		print_op(a, "rr\n", 3, OP_RR);
}
