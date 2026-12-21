/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 10:52:26 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:43:16 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	swap(t_stack *stack)
{
	int	save;

	if (!stack || stack->size < 2)
		return (0);
	save = stack->data[0];
	stack->data[0] = stack->data[1];
	stack->data[1] = save;
	return (1);
}

void	sa(t_stack *a)
{
	if (swap(a))
	{
		ft_putstr_fd("sa\n", 1);
		count_op(a, OP_SA);
	}
}

void	sb(t_stack *b)
{
	if (swap(b))
	{
		ft_putstr_fd("sb\n", 1);
		count_op(b, OP_SB);
	}
}

void	ss(t_stack *a, t_stack *b)
{
	if (swap(a) || swap(b))
	{
		ft_putstr_fd("ss\n", 1);
		count_op(a, OP_SS);
	}
}
