/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:45:02 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:43:16 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	rotate(t_stack *stack)
{
	int	save;

	if (!stack || stack->size < 2)
		return (0);
	save = stack->data[0];
	shift_up(stack);
	stack->data[stack->size - 1] = save;
	return (1);
}

void	ra(t_stack *a)
{
	if (rotate(a))
	{
		ft_putstr_fd("ra\n", 1);
		count_op(a, OP_RA);
	}
}

void	rb(t_stack *b)
{
	if (rotate(b))
	{
		ft_putstr_fd("rb\n", 1);
		count_op(b, OP_RB);
	}
}

void	rr(t_stack *a, t_stack *b)
{
	if (rotate(a) || rotate(b))
	{
		ft_putstr_fd("rr\n", 1);
		count_op(a, OP_RR);
	}
}
