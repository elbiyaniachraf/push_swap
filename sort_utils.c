/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:44:15 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/23 11:59:56 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate_to_top(t_stack *a, int pos)
{
	int	rotations;

	if (!a || a->size <= 1 || pos < 0 || pos >= a->size)
		return ;
	if (pos <= a->size / 2)
	{
		while (pos > 0)
		{
			ra(a);
			pos--;
		}
	}
	else
	{
		rotations = a->size - pos;
		while (rotations > 0)
		{
			rra(a);
			rotations--;
		}
	}
}

void	rotate_b_to_top(t_stack *b, int pos)
{
	int	rotations;

	if (!b || b->size <= 1 || pos < 0 || pos >= b->size)
		return ;
	if (pos <= b->size / 2)
	{
		while (pos > 0)
		{
			rb(b);
			pos--;
		}
	}
	else
	{
		rotations = b->size - pos;
		while (rotations > 0)
		{
			rrb(b);
			rotations--;
		}
	}
}
