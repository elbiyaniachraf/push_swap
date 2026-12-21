/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:47:00 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/07 22:54:41 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	shift_up(t_stack *s)
{
	int	i;

	if (!s || s->size < 2)
		return ;
	i = 0;
	while (i < s->size - 1)
	{
		s->data[i] = s->data[i + 1];
		i++;
	}
}

void	shift_down(t_stack *s)
{
	int	i;

	if (!s || s->size < 2)
		return ;
	i = s->size - 1;
	while (i > 0)
	{
		s->data[i] = s->data[i - 1];
		i--;
	}
}

int	is_sorted(t_stack *s)
{
	int	i;

	if (!s)
		return (1);
	i = 0;
	while (i < s->size - 1)
	{
		if (s->data[i] > s->data[i + 1])
			return (0);
		i++;
	}
	return (1);
}

int	find_min_pos(t_stack *s)
{
	int	min;
	int	i;

	if (!s || !s->data || s->size <= 0)
		return (-1);
	min = 0;
	i = 1;
	while (i < s->size)
	{
		if (s->data[i] < s->data[min])
			min = i;
		i++;
	}
	return (min);
}

int	find_max_pos(t_stack *s)
{
	int	max;
	int	i;

	if (!s || !s->data || s->size <= 0)
		return (-1);
	i = 1;
	max = 0;
	while (i < s->size)
	{
		if (s->data[i] > s->data[max])
			max = i;
		i++;
	}
	return (max);
}
