/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:27:08 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:42:56 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_two(t_stack *a)
{
	if (a->data[0] > a->data[1])
		sa(a);
}

static void	sort_three(t_stack *a)
{
	if (find_max_pos(a) == 0)
		ra(a);
	else if (find_max_pos(a) == 1)
		rra(a);
	if (a->data[0] > a->data[1])
		sa(a);
}

static void	sort_five(t_stack *a, t_stack *b)
{
	int	pos;

	while (a->size > 3)
	{
		pos = find_min_pos(a);
		rotate_to_top(a, pos);
		pb(a, b);
	}
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}

void	sort_small(t_stack *a, t_stack *b)
{
	if (a->size == 2)
		sort_two(a);
	else if (a->size == 3)
		sort_three(a);
	else if (a->size == 4 || a->size == 5)
		sort_five(a, b);
}
