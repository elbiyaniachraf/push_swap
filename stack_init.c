/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 10:23:25 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/17 09:20:58 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	init_stack(t_stack *s, int capacity)
{
	if (!s)
		return (0);
	s->data = NULL;
	s->size = 0;
	s->capacity = 0;
	if (capacity <= 0)
		return (0);
	s->data = malloc(sizeof(int) * capacity);
	if (!s->data)
		return (0);
	s->capacity = capacity;
	return (1);
}
