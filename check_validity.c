/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_validity.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:38:13 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/14 17:21:42 by mabughar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_validity(int argc, char *argv[], int start)
{
	int	index;
	int	digits;

	while (start < argc)
	{
		index = 0;
		digits = 0;
		if (argv[start][index] == '+' || argv[start][index] == '-')
			index++;
		while (argv[start][index] != '\0')
		{
			if (argv[start][index] >= '0' && argv[start][index] <= '9')
			{
				digits++;
				index++;
			}
			else
				return (0);
		}
		if (digits == 0)
			return (0);
		start++;
	}
	return (1);
}
