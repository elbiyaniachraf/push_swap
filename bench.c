/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 22:43:53 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/20 18:10:11 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_disorder(double disorder)
{
	int	n;

	n = (int)(disorder * 10000);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(n / 100, 2);
	ft_putstr_fd(".", 2);
	if (n % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(n % 100, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(t_stack *a, t_flags *f, double disorder)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (f->strategy == SIMPLE)
		ft_putstr_fd("Simple / O(n²)\n", 2);
	else if (f->strategy == MEDIUM)
		ft_putstr_fd("Medium / O(n√n)\n", 2);
	else if (f->strategy == COMPLEX)
		ft_putstr_fd("Complex / O(n log n)\n", 2);
	else if (a->size <= 5)
		ft_putstr_fd("Adaptive / O(1)\n", 2);
	else if (disorder < 0.2)
		ft_putstr_fd("Adaptive / O(n²)\n", 2);
	else if (disorder < 0.5)
		ft_putstr_fd("Adaptive / O(n√n)\n", 2);
	else
		ft_putstr_fd("Adaptive / O(n log n)\n", 2);
}

static void	print_ops(t_stats *stats)
{
	const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};
	int			i;

	ft_putstr_fd("[bench] ", 2);
	i = 0;
	while (i < OP_COUNT)
	{
		ft_putstr_fd((char *)names[i], 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(stats->ops[i], 2);
		if (i == OP_PA)
			ft_putstr_fd(" ", 2);
		else if (i == OP_PB)
			ft_putstr_fd("\n[bench] ", 2);
		else if (i < OP_COUNT - 1)
			ft_putstr_fd(" ", 2);
		i++;
	}
	ft_putstr_fd("\n", 2);
}

void	bench(t_stack *a, t_flags *f, double disorder)
{
	print_disorder(disorder);
	print_strategy(a, f, disorder);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(get_total(a->stats), 2);
	ft_putstr_fd("\n", 2);
	print_ops(a->stats);
}
