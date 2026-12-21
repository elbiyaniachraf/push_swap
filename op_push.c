/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:40:34 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:43:16 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	push(t_stack *src, t_stack *dest)
{
	int	save;

	if (!src || !dest || src->size == 0)
		return (0);
	if (dest->size >= dest->capacity)
		return (0);
	save = src->data[0];
	shift_up(src);
	src->size--;
	dest->size++;
	shift_down(dest);
	dest->data[0] = save;
	return (1);
}

void	pa(t_stack *a, t_stack *b)
{
	if (push(b, a))
	{
		ft_putstr_fd("pa\n", 1);
		count_op(a, OP_PA);
	}
}

void	pb(t_stack *a, t_stack *b)
{
	if (push(a, b))
	{
		ft_putstr_fd("pb\n", 1);
		count_op(a, OP_PB);
	}
}
