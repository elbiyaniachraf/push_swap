/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 07:38:46 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/17 10:25:55 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	handle_strategy(t_flags *f, const char *arg)
{
	if (ft_strcmp(arg, "--adaptive") == 0)
		f->strategy = ADAPTIVE;
	else if (ft_strcmp(arg, "--simple") == 0)
		f->strategy = SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		f->strategy = MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		f->strategy = COMPLEX;
	else
		return (0);
	return (1);
}

static int	is_strategy(const char *arg)
{
	return (ft_strcmp(arg, "--adaptive") == 0
		|| ft_strcmp(arg, "--simple") == 0
		|| ft_strcmp(arg, "--medium") == 0
		|| ft_strcmp(arg, "--complex") == 0);
}

static int	handle_flag(t_flags *f, const char *arg, int *found, int *fd_bench)
{
	if (ft_strcmp(arg, "--bench") == 0)
	{
		if (*fd_bench == 1)
			return (0);
		*fd_bench = 1;
		f->bench = 1;
	}
	else if (is_strategy(arg))
	{
		if (*found == 1)
			return (0);
		*found = 1;
		handle_strategy(f, arg);
	}
	else if (arg[0] == '-' && arg[1] == '-')
		return (0);
	else
		return (-1);
	return (1);
}

int	parse_flags(int argc, char **argv, t_flags *f)
{
	int	i;
	int	found;
	int	found_bench;
	int	status;

	if (!f || !argv)
		return (0);
	f->strategy = ADAPTIVE;
	f->bench = 0;
	f->first_arg = argc;
	i = 1;
	found = 0;
	found_bench = 0;
	while (i < argc)
	{
		status = handle_flag(f, argv[i], &found, &found_bench);
		if (status == 0)
			return (0);
		if (status == -1)
			break ;
		i++;
	}
	f->first_arg = i;
	return (1);
}
