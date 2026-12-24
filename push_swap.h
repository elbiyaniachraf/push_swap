/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 05:46:20 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/20 18:19:46 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef struct s_stats
{
	int	ops[OP_COUNT];
}	t_stats;



typedef struct s_stack
{
	int		*data;
	int		size;
	int		capacity;
	t_stats	*stats;
}	t_stack;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef struct s_flags
{
	t_strategy	strategy;
	int			bench;
	int			first_arg;
}	t_flags;

typedef struct s_input
{
	int		arg_count;
	int		capacity;
}	t_input;

int		init_stack(t_stack *s, int n);
void	free_stack(t_stack *s);

void	shift_up(t_stack *s);
void	shift_down(t_stack *s);
int		is_sorted(t_stack *s);
int		find_min_pos(t_stack *s);
int		find_max_pos(t_stack *s);

void	init_stats(t_stats *st);
void	count_op(t_stack *s, t_op op);
int		get_total(t_stats *st);

size_t	ft_strlen(const char *s);
void	ft_putstr_fd(const char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
int		ft_strcmp(const char *s1, const char *s2);

char	**ft_split(char const *s, char c);
int		count_numbers(char **argv, int count);
int		parse_flags(int argc, char **argv, t_flags *f);
int		parse_args(char **argv, int count, t_stack *a);
long	ft_atol(const char *s);
int		is_number(const char *s);
int		has_duplicate(t_stack *s);

int		normalize(t_stack *s);
double	get_disorder(t_stack *s);

int		swap(t_stack *stack);
int		rotate(t_stack *stack);
int		reverse(t_stack *stack);
int		push(t_stack *src, t_stack *dest);

void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);

void	rotate_to_top(t_stack *a, int pos);
void	rotate_b_to_top(t_stack *a, int pos);
void	sort_small(t_stack *a, t_stack *b);
void	sort_simple(t_stack *a, t_stack *b);
void	sort_medium(t_stack *a, t_stack *b);
void	sort_complex(t_stack *a, t_stack *b);
void	sort_adaptive(t_stack *a, t_stack *b, double disorder);

void	run(t_stack *a, t_stack *b, t_flags *f);
void	bench(t_stack *a, t_flags *f, double disorder);

#endif