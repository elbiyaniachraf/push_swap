/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 22:35:43 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 11:10:08 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	run_strategy(t_stack *a, t_stack *b, t_flags *f, double disorder)
{
	if (f->strategy == SIMPLE)
		sort_simple(a, b);
	else if (f->strategy == MEDIUM)
		sort_medium(a, b);
	else if (f->strategy == COMPLEX)
		sort_complex(a, b);
	else
	{
		if (a->size <= 5)
			sort_small(a, b);
		else
			sort_adaptive(a, b, disorder);
	}
}

void	run(t_stack *a, t_stack *b, t_flags *f)
{
	double	disorder;

	disorder = get_disorder(a);
	if (!is_sorted(a))
		run_strategy(a, b, f, disorder);
	if (f->bench == 1)
		bench(a, f, disorder);
}
