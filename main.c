/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:35:18 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/21 14:24:47 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	zero_stack(t_stack *s)
{
	s->data = NULL;
	s->size = 0;
	s->capacity = 0;
	s->stats = NULL;
}

static void	init_program(t_stack *a, t_stack *b, t_stats *stats)
{
	zero_stack(a);
	zero_stack(b);
	init_stats(stats);
	a->stats = stats;
	b->stats = stats;
}

static int	exit_error(t_stack *a, t_stack *b)
{
	ft_putstr_fd("Error\n", 2);
	free_stack(a);
	free_stack(b);
	return (1);
}

static int	prepare(t_stack *a, t_stack *b, char **argv, t_input p)
{
	if (!init_stack(a, p.capacity) || !init_stack(b, p.capacity))
		return (0);
	if (!parse_args(argv, p.arg_count, a) || !normalize(a))
		return (0);
	return (1);
}

int	main(int argc, char **argv)
{
	t_flags	f;
	t_stack	a;
	t_stack	b;
	t_stats	stats;
	t_input	p;

	init_program(&a, &b, &stats);
	if (argc < 2)
		return (0);
	if (!parse_flags(argc, argv, &f))
		return (exit_error(&a, &b));
	p.arg_count = argc - f.first_arg;
	if (p.arg_count == 0)
		return (exit_error(&a, &b));
	p.capacity = count_numbers(argv + f.first_arg, p.arg_count);
	if (p.capacity == 0)
		return (exit_error(&a, &b));
	if (!prepare(&a, &b, argv + f.first_arg, p))
		return (exit_error(&a, &b));
	run(&a, &b, &f);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
