/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:54:45 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/20 10:59:58 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_chunks(int stack_size)
{
	int	chunks;

	chunks = 1;
	while (chunks * chunks < stack_size)
		chunks++;
	return (chunks);
}

static void	push_chunk(t_stack *a, t_stack *b, int chunk_start, int chunk_end)
{
	int	rank;
	int	count;

	count = chunk_end - chunk_start + 1;
	while (count > 0)
	{
		rank = a->data[0];
		if (rank >= chunk_start && rank <= chunk_end)
		{
			pb(a, b);
			if (rank < (chunk_start + chunk_end) / 2 && b->size > 1)
				rb(b);
			count--;
		}
		else
			ra(a);
	}
}

static void	push_back(t_stack *a, t_stack *b)
{
	int	pos;

	while (b->size > 0)
	{
		pos = find_max_pos(b);
		rotate_b_to_top(b, pos);
		pa(a, b);
	}
}

void	sort_medium(t_stack *a, t_stack *b)
{
	int	stack_size;
	int	chunk_size;
	int	chunk_start;
	int	chunk_end;
	int	chunk;

	if (is_sorted(a))
		return ;
	stack_size = a->size;
	chunk = get_chunks(stack_size);
	chunk_size = (stack_size + chunk - 1) / chunk;
	chunk_start = 0;
	while (chunk_start < stack_size)
	{
		chunk_end = chunk_start + chunk_size - 1;
		if (chunk_end > stack_size - 1)
			chunk_end = stack_size - 1;
		push_chunk(a, b, chunk_start, chunk_end);
		chunk_start += chunk_size;
	}
	push_back(a, b);
}
