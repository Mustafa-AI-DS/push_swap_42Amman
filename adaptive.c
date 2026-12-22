/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:37:04 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 16:37:11 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive(t_stack *a, t_stack *b, double disorder)
{
	if (!a || !b)
		return ;
	if (disorder < 0.2)
		simple(a, b);
	else if (disorder < 0.5)
		medium(a, b);
	else
		complex(a, b);
}

void	sort_by_strategy(t_stack *a, t_stack *b,
		char *strategy, double disorder)
{
	if (!ft_strcmp(strategy, "--simple"))
		simple(a, b);
	else if (!ft_strcmp(strategy, "--medium"))
		medium(a, b);
	else if (!ft_strcmp(strategy, "--complex"))
		complex(a, b);
	else
		adaptive(a, b, disorder);
}
