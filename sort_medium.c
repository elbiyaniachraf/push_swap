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
	int	count;

	count = 1;
	while (count * count < stack_size)
		count++;
	chunks = count / 2;
	if (chunks < 1)
		chunks = 1;
	return (chunks);
}

static void	push_chunk(t_stack *a, t_stack *b, int chunk_start, int chunk_end)
{
	int	i;
	int	rank;
	int	count;

	i = 0;
	count = a->size;
	while (i < count)
	{
		rank = a->data[0];
		if (rank >= chunk_start && rank <= chunk_end)
			pb(a, b);
		else
			ra(a);
		i++;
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

static void	push_all_chunks(t_stack *a, t_stack *b,
		int stack_size, int chunk_size)
{
	int	chunk_start;
	int	chunk_end;

	chunk_end = stack_size - 1;
	while (chunk_end >= 0)
	{
		chunk_start = chunk_end - chunk_size + 1;
		if (chunk_start < 0)
			chunk_start = 0;
		push_chunk(a, b, chunk_start, chunk_end);
		push_back(a, b);
		chunk_end = chunk_start - 1;
	}
}

void	sort_medium(t_stack *a, t_stack *b)
{
	int	stack_size;
	int	chunks;
	int	chunk_size;

	if (is_sorted(a))
		return ;
	stack_size = a->size;
	chunks = get_chunks(stack_size);
	chunk_size = (stack_size + chunks - 1) / chunks;
	push_all_chunks(a, b, stack_size, chunk_size);
}
