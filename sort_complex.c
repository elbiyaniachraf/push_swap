/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 22:45:16 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 10:43:16 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	radix_pass(t_stack *a, t_stack *b, int bit)
{
	int	i;
	int	n;

	i = 0;
	n = a->size;
	while (i < n)
	{
		if (((a->data[0] >> bit) & 1) == 0)
			pb(a, b);
		else
			ra(a);
		i++;
	}
	while (b->size > 0)
		pa(a, b);
}

void	sort_complex(t_stack *a, t_stack *b)
{
	int	max_rank;
	int	max_bits;
	int	bit;

	if (is_sorted(a))
		return ;
	max_rank = a->size - 1;
	max_bits = 0;
	while (max_rank > 0)
	{
		max_rank >>= 1;
		max_bits++;
	}
	bit = 0;
	while (bit < max_bits)
	{
		radix_pass(a, b, bit);
		bit++;
	}
}
