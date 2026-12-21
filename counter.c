/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   counter.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 22:02:09 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/07 22:19:04 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_stats(t_stats *st)
{
	int	i;

	if (!st)
		return ;
	i = 0;
	while (i < OP_COUNT)
	{
		st->ops[i] = 0;
		i++;
	}
}

void	count_op(t_stack *s, t_op op)
{
	if (!s || !s->stats)
		return ;
	if (op < OP_SA || op >= OP_COUNT)
		return ;
	s->stats->ops[op]++;
}

int	get_total(t_stats *st)
{
	int	i;
	int	total;

	if (!st)
		return (0);
	i = 0;
	total = 0;
	while (i < OP_COUNT)
	{
		total += st->ops[i];
		i++;
	}
	return (total);
}
