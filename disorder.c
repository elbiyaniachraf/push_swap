/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:26:23 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/13 15:13:02 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_mistakes(t_stack *stack)
{
	int	i;
	int	j;
	int	mistakes;

	mistakes = 0;
	i = 0;
	while (i < stack->size - 1)
	{
		j = i + 1;
		while (j < stack->size)
		{
			if (stack->data[i] > stack->data[j])
				mistakes++;
			j++;
		}
		i++;
	}
	return (mistakes);
}

double	get_disorder(t_stack *s)
{
	int	total_pairs;
	int	mistakes;
	int	n;

	n = s->size;
	total_pairs = n * (n - 1) / 2;
	if (!total_pairs)
		return (0.0);
	mistakes = get_mistakes(s);
	return ((double)mistakes / total_pairs);
}
