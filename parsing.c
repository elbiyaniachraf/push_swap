/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 06:33:27 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/24 08:40:38 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

static int	add_number(t_stack *a, char *str)
{
	long	value;

	if (!is_number(str))
		return (0);
	value = ft_atol(str);
	if (value < INT_MIN || value > INT_MAX)
		return (0);
	if (a->size >= a->capacity)
		return (0);
	a->data[a->size++] = (int)value;
	return (1);
}

static int	parse_argument(char *arg, t_stack *a)
{
	char	**numbers;
	int		i;

	numbers = ft_split(arg, ' ');
	if (!numbers)
		return (0);
	if (!numbers[0])
	{
		free_split(numbers);
		return (0);
	}
	i = 0;
	while (numbers[i])
	{
		if (!add_number(a, numbers[i]))
		{
			free_split(numbers);
			return (0);
		}
		i++;
	}
	free_split(numbers);
	return (1);
}

int	parse_args(char **argv, int count, t_stack *a)
{
	int		i;

	if (!argv || !a)
		return (0);
	i = 0;
	while (i < count)
	{
		if (!parse_argument(argv[i], a))
			return (0);
		i++;
	}
	if (has_duplicate(a))
		return (0);
	return (1);
}
