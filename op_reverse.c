/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_reverse.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:06:37 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:43:16 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	reverse(t_stack *stack)
{
	int	save;

	if (!stack || stack->size < 2)
		return (0);
	save = stack->data[stack->size - 1];
	shift_down(stack);
	stack->data[0] = save;
	return (1);
}

void	rra(t_stack *a)
{
	if (reverse(a))
	{
		ft_putstr_fd("rra\n", 1);
		count_op(a, OP_RRA);
	}
}

void	rrb(t_stack *b)
{
	if (reverse(b))
	{
		ft_putstr_fd("rrb\n", 1);
		count_op(b, OP_RRB);
	}
}

void	rrr(t_stack *a, t_stack *b)
{
	if (reverse(a) || reverse(b))
	{
		ft_putstr_fd("rrr\n", 1);
		count_op(a, OP_RRR);
	}
}
