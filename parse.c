/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:40:05 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/16 13:39:06 by yjarrar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_array(char **array)
{
	int	i;

	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

static int	is_duplicate(t_stack *a, int number)
{
	t_node	*current;

	current = a->top;
	while (current)
	{
		if (current->content == number)
			return (1);
		current = current->next;
	}
	return (0);
}

static int	parse(char **array, t_stack *a)
{
	int	i;
	int	number;

	i = 0;
	while (array[i])
		i++;
	if (i == 0 || !check_validity(i, array, 0))
		return (0);
	i = 0;
	while (array[i])
	{
		if (!ft_atoi(array[i], &number)
			|| is_duplicate(a, number)
			|| !add_bottom(a, number))
			return (0);
		i++;
	}
	return (1);
}

int	parse_numbers(int argc, char *argv[], int start, t_stack *a)
{
	char	**array;
	int		success;

	while (start < argc)
	{
		array = ft_split(argv[start], ' ');
		if (!array)
			return (0);
		success = parse(array, a);
		free_array(array);
		if (!success)
			return (0);
		start++;
	}
	return (1);
}
