/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:39:05 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:39:07 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_stack *a)
{
	t_node		*current;
	t_node		*current2;
	long long	mistakes;
	long long	total_pairs;

	if (!a || a->size < 2)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	current = a->top;
	while (current)
	{
		current2 = current->next;
		while (current2)
		{
			total_pairs++;
			if (current->content > current2->content)
				mistakes++;
			current2 = current2->next;
		}
		current = current->next;
	}
	return ((double)mistakes / total_pairs);
}
