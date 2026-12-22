/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ranks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:41:23 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 17:19:26 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_ranks(t_stack *a)
{
	int		count;
	t_node	*current;
	t_node	*current2;

	if (!a)
		return ;
	current = a->top;
	while (current != NULL)
	{
		count = 0;
		current2 = a->top;
		while (current2 != NULL)
		{
			if (current->content > current2->content)
				count++;
			current2 = current2->next;
		}
		current->rank = count;
		current = current->next;
	}
}
