/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 18:51:45 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/18 11:08:48 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"
#include "push_swap.h"

int	handle_swap(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "sa") == 0)
		swap(a);
	else if (ft_strcmp(line, "sb") == 0)
		swap(b);
	else if (ft_strcmp(line, "ss") == 0)
	{
		swap(a);
		swap(b);
	}
	else
		return (0);
	return (1);
}

int	handle_rotate(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "ra") == 0)
		rotate(a);
	else if (ft_strcmp(line, "rb") == 0)
		rotate(b);
	else if (ft_strcmp(line, "rr") == 0)
	{
		rotate(a);
		rotate(b);
	}
	else
		return (0);
	return (1);
}

int	handle_reverse(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "rra") == 0)
		reverse(a);
	else if (ft_strcmp(line, "rrb") == 0)
		reverse(b);
	else if (ft_strcmp(line, "rrr") == 0)
	{
		reverse(a);
		reverse(b);
	}
	else
		return (0);
	return (1);
}

int	handle_push(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "pa") == 0)
		push(b, a);
	else if (ft_strcmp(line, "pb") == 0)
		push(a, b);
	else
		return (0);
	return (1);
}

int	handle_operation(char *line, t_stack *a, t_stack *b)
{
	if (handle_swap(line, a, b))
		return (1);
	if (handle_rotate(line, a, b))
		return (1);
	if (handle_reverse(line, a, b))
		return (1);
	if (handle_push(line, a, b))
		return (1);
	return (0);
}
