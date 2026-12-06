/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 08:50:52 by basianno          #+#    #+#             */
/*   Updated: 2026/12/06 18:54:38 by basianno         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include "ft_printf.h"

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	BENCH,
	UNKNOWN
}	t_strategy;

typedef struct s_stack
{
	int	*data;
	int	size;
}	t_stack;

typedef struct s_data
{
	t_stack	a;
	t_stack	b;
	int		operation[OP_COUNT];
	int		bench;
	int		strategy;
	int		used;
}	t_data;

/* parsing: parse_flag.c, check.c, parse_numbers.c */
int		check_flag(char *str);
int		parse_args(int ac, char **av, t_data *data);
int		count_args(int ac, char **av, int start, t_data *data);
int		is_valid_number(char *str);
int		args_atoi(char *str, int *result);
int		check_no_doublons(t_stack *stack, int nbr);
void	parse_numbers(int ac, char **av, int start, t_data *data);

/* errors and memory: error.c */
void	free_all(t_data *data);
void	free_split(char **tab);
void	error_exit(t_data *data, char **tab);

/* raw moves, no output: raw_moves.c */
void	swap(t_stack *stack);
void	push(t_stack *from, t_stack *to);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);

/* operations, printed and counted: swap.c, push.c, rotate.c, reverse.c */
void	sa(t_data *data);
void	sb(t_data *data);
void	ss(t_data *data);
void	pa(t_data *data);
void	pb(t_data *data);
void	ra(t_data *data);
void	rb(t_data *data);
void	rr(t_data *data);
void	rra(t_data *data);
void	rrb(t_data *data);
void	rrr(t_data *data);

/* input analysis: disorder.c, rank.c, stack_utils.c */
double	disorder_check(const t_stack *stack);
int		rank_input(t_stack *stack);
int		find_min(t_stack *stack);
int		find_max(t_stack *stack);

/* simple strategy, O(n^2): sort_simple.c */
void	sort_three(t_data *data);
void	push_mins(t_data *data);
void	sort_simple(t_data *data);

/* medium strategy, O(n sqrt n): sort_medium.c */
int		ft_sqrt(int n);
void	bring_closest(t_data *data, int limit);
void	push_chunks(t_data *data);
void	push_back_max(t_data *data);
void	sort_medium(t_data *data);

/* complex strategy, O(n log n): sort_complex.c */
int		get_max_bits(t_data *data);
void	radix_pass_b(t_data *data, int k);
void	radix_pass_a(t_data *data, int k);
void	sort_complex(t_data *data);

/* adaptive strategy and dispatch: sort_adaptive.c, sort_stack.c */
void	sort_adaptive(t_data *data);
void	sort_stack(t_data *data);

/* benchmark output: bench.c, bench_utils.c */
void	write_op(char *name, int count);
void	write_bench_disorder(double disorder);
void	write_bench_strategy(t_data *data);
void	write_bench_total_ops(t_data *data);
void	write_bench_ops(t_data *data);
void	write_bench(t_data *data, double disorder);

#endif
