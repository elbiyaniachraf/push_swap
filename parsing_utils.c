/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 06:33:30 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/16 18:38:57 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static long	get_number(const char *s, int *i, int sign)
{
	long	result;
	int		digit;

	result = 0;
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		digit = s[*i] - '0';
		if (result > (LONG_MAX - digit) / 10)
			return (LONG_MAX);
		result = result * 10 + digit;
		(*i)++;
	}
	return (result * sign);
}

long	ft_atol(const char *s)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i] == '-')
			sign = -1;
		i++;
	}
	result = get_number(s, &i, sign);
	return (result);
}

int	is_number(const char *s)
{
	int	i;

	if (!s || !s[0])
		return (0);
	i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	has_duplicate(t_stack *s)
{
	int	i;
	int	j;

	if (!s || s->size < 2)
		return (0);
	i = 0;
	while (i < s->size - 1)
	{
		j = i + 1;
		while (j < s->size)
		{
			if (s->data[i] == s->data[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	count_numbers(char **argv, int count)
{
	int	i;
	int	j;
	int	total;

	i = 0;
	total = 0;
	while (i < count)
	{
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] != ' ' && (j == 0 || argv[i][j - 1] == ' '))
				total++;
			j++;
		}
		i++;
	}
	return (total);
}
