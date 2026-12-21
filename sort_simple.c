/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 18:22:49 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:42:59 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_simple(t_stack *a, t_stack *b)
{
	int	pos;

	while (a->size > 0 && !is_sorted(a))
	{
		pos = find_min_pos(a);
		rotate_to_top(a, pos);
		if (is_sorted(a))
			break ;
		pb(a, b);
	}
	while (b->size > 0)
		pa(a, b);
}
