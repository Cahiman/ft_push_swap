/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 08:50:52 by basianno          #+#    #+#             */
/*   Updated: 2026/12/06 16:48:31 by yboutakh         ###   ########.fr       */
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

int		check_flag(char *str);
int		parse_args(int ac, char **av, t_data *data);
int		is_valid_number(char *str);
int		args_atoi(char *str, int *result);
int		check_no_doublons(t_stack *stack, int nbr);
int		count_args(int ac, char **av, int start, t_data *data);

void	parse_numbers(int ac, char **av, int start, t_data *data);

void	swap(t_stack *stack);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);
void	push(t_stack *from, t_stack *to);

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

void	free_all(t_data *data);
void	free_split(char **tab);
void	error_exit(t_data *data, char **tab);

void	print_stacks(t_data *data); // A ENLEVER PLUS TARD

double	disorder_check(const t_stack *stack);
int		rank_input(t_stack *stack);

int		find_max(t_stack *stack);
int		find_min(t_stack *stack);
void	sort_three(t_data *data);
void	push_mins(t_data *data);
void	sort_simple(t_data *data);

int		ft_sqrt(int n);
void	push_chunks(t_data *data);
void	push_back_max(t_data *data);
void	sort_medium(t_data *data);
void	bring_closest(t_data *data, int limit);

int		get_max_bits(t_data *data);
void	radix_pass_a(t_data *data, int k);
void	radix_pass_b(t_data *data, int k);
void	sort_complex(t_data *data);

void	sort_adaptive(t_data *data);

void	sort_stack(t_data *data);

void	write_bench_disorder(double disorder);
void	write_bench_strategy(t_data *data);
void	write_bench_total_ops(t_data *data);
void	write_op(char *name, int count);
void	write_bench_ops(t_data *data);
void	write_bench(t_data *data, double disorder);
#endif
