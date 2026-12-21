/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:19:28 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/20 16:36:39 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "checker_bonus.h"
#include "gnl_bonus.h"

static void	zero_stack(t_stack *s)
{
	s->data = NULL;
	s->size = 0;
	s->capacity = 0;
	s->stats = NULL;
}

static int	exit_error(t_stack *a, t_stack *b)
{
	ft_putstr_fd("Error\n", 2);
	free_stack(a);
	free_stack(b);
	return (1);
}

static int	read_instructions(t_stack *a, t_stack *b)
{
	char	*line;
	int		len;

	line = get_next_line(0);
	while (line != NULL)
	{
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (!handle_operation(line, a, b))
		{
			free(line);
			return (0);
		}
		free(line);
		line = get_next_line(0);
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	int		capacity;

	zero_stack(&a);
	zero_stack(&b);
	if (argc < 2)
		return (0);
	capacity = count_numbers(argv + 1, argc - 1);
	if (capacity == 0)
		return (exit_error(&a, &b));
	if (!init_stack(&a, capacity) || !init_stack(&b, capacity))
		return (exit_error(&a, &b));
	if (!parse_args(argv + 1, argc - 1, &a))
		return (exit_error(&a, &b));
	if (!read_instructions(&a, &b))
		return (exit_error(&a, &b));
	if (is_sorted(&a) && b.size == 0)
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
