/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:42:52 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:55:03 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_stack(t_stack *stack)
{
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
	stack->bench = NULL;
}

t_node	*new_node(int content)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (node == NULL)
		return (NULL);
	node->content = content;
	node->rank = -1;
	node->next = NULL;
	node->prev = NULL;
	return (node);
}

int	add_bottom(t_stack *stack, int content)
{
	t_node	*node;

	node = new_node(content);
	if (node == NULL)
		return (0);
	if (stack->top == NULL)
		stack->top = node;
	else
	{
		node->prev = stack->bottom;
		stack->bottom->next = node;
	}
	stack->bottom = node;
	stack->size++;
	return (1);
}

void	clear_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	current = stack->top;
	while (current != NULL)
	{
		next = current->next;
		free(current);
		current = next;
	}
	init_stack(stack);
}
