/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:42:59 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 17:28:31 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	swap(t_stack *stack)
{
	int	temp_content;
	int	temp_rank;

	if (!stack || stack->size < 2)
		return (0);
	else
	{
		temp_content = stack->top->content;
		stack->top->content = stack->top->next->content;
		stack->top->next->content = temp_content;
		temp_rank = stack->top->rank;
		stack->top->rank = stack->top->next->rank;
		stack->top->next->rank = temp_rank;
	}
	return (1);
}

void	sa(t_stack *a)
{
	if (swap(a))
		print_op(a, "sa\n", 3, OP_SA);
}

void	sb(t_stack *b)
{
	if (swap(b))
		print_op(b, "sb\n", 3, OP_SB);
}

void	ss(t_stack *a, t_stack *b)
{
	int	result_a;
	int	result_b;

	result_a = swap(a);
	result_b = swap(b);
	if (result_a || result_b)
		print_op(a, "ss\n", 3, OP_SS);
}
