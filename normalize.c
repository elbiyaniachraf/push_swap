/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normalize.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:50:55 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/17 11:06:38 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ranking(t_stack *s, int *ranks)
{
	int	i;
	int	j;
	int	rank;

	i = 0;
	while (i < s->size)
	{
		j = 0;
		rank = 0;
		while (j < s->size)
		{
			if (s->data[i] > s->data[j])
				rank++;
			j++;
		}
		ranks[i] = rank;
		i++;
	}
}

int	normalize(t_stack *s)
{
	int	*ranks;
	int	i;

	if (!s || !s->data || s->size <= 0)
		return (0);
	ranks = malloc(sizeof(int) * s->size);
	if (!ranks)
		return (0);
	ranking(s, ranks);
	i = 0;
	while (i < s->size)
	{
		s->data[i] = ranks[i];
		i++;
	}
	free(ranks);
	return (1);
}
