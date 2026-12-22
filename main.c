/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabughar <mabughar@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:39:20 by mabughar          #+#    #+#             */
/*   Updated: 2026/12/16 13:38:03 by yjarrar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	identify_flags(int argc, char *argv[], t_options *options)
{
	int	counter;
	int	flags;

	flags = 0;
	counter = 1;
	while (counter < argc)
	{
		if (!ft_strcmp(argv[counter], "--simple")
			|| !ft_strcmp(argv[counter], "--medium")
			|| !ft_strcmp(argv[counter], "--complex")
			|| !ft_strcmp(argv[counter], "--adaptive"))
		{
			options->strategy = argv[counter];
			flags++;
		}
		else if (!ft_strcmp(argv[counter], "--bench"))
			options->bench++;
		else
			break ;
		counter++;
	}
	options->start = counter;
	if (flags > 1 || options->bench > 1 || options->start >= argc)
		return (0);
	return (1);
}

static void	set_options_default(t_options *options)
{
	options->strategy = "--adaptive";
	options->bench = 0;
	options->start = 1;
}

int	main(int argc, char *argv[])
{
	t_stack		a;
	t_stack		b;
	t_options	options;

	if (argc < 2)
		return (0);
	set_options_default(&options);
	init_stack(&a);
	init_stack(&b);
	if (!identify_flags(argc, argv, &options))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (!parse_numbers(argc, argv, options.start, &a))
	{
		clear_stack(&a);
		clear_stack(&b);
		write(2, "Error\n", 6);
		return (1);
	}
	run_sort(&a, &b, &options);
	clear_stack(&a);
	clear_stack(&b);
	return (0);
}
