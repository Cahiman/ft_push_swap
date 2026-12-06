/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:03:02 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 16:49:52 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	write_bench_disorder(double disorder)
{
	int	integer;
	int	decimal;
	int	int_disorder;

	ft_putstr_fd("[bench] disorder:  ", 2);
	disorder *= 10000;
	disorder += 0.5;
	int_disorder = (int)disorder;
	integer = int_disorder / 100;
	decimal = int_disorder % 100;
	ft_putnbr_fd(integer, 2);
	ft_putchar_fd('.', 2);
	ft_putnbr_fd(decimal / 10, 2);
	ft_putnbr_fd(decimal % 10, 2);
	ft_putstr_fd("%\n", 2);
}

void	write_bench_strategy(t_data *data)
{
	ft_putstr_fd("[bench] strategy:  ", 2);
	if (data->strategy == SIMPLE)
		ft_putstr_fd("Simple / ", 2);
	else if (data->strategy == MEDIUM)
		ft_putstr_fd("Medium / ", 2);
	else if (data->strategy == COMPLEX)
		ft_putstr_fd("Complex / ", 2);
	else if (data->strategy == ADAPTIVE)
		ft_putstr_fd("Adaptive / ", 2);
	if (data->used == SIMPLE)
		ft_putstr_fd("O(n²)", 2);
	else if (data->used == MEDIUM)
		ft_putstr_fd("O(n√n)", 2);
	else if (data->used == COMPLEX)
		ft_putstr_fd("O(n log n)", 2);
	ft_putstr_fd("\n", 2);
}

void	write_bench_total_ops(t_data *data)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < OP_COUNT)
	{
		total += data->operation[i];
		i++;
	}
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total, 2);
	ft_putstr_fd("\n", 2);
}

void	write_bench_ops(t_data *data)
{
	ft_putstr_fd("[bench]", 2);
	write_op(" sa: ", data->operation[SA]);
	write_op(" sb: ", data->operation[SB]);
	write_op(" ss: ", data->operation[SS]);
	write_op(" pa: ", data->operation[PA]);
	write_op(" pb: ", data->operation[PB]);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench]", 2);
	write_op(" ra: ", data->operation[RA]);
	write_op(" rb: ", data->operation[RB]);
	write_op(" rr: ", data->operation[RR]);
	write_op(" rra: ", data->operation[RRA]);
	write_op(" rrb: ", data->operation[RRB]);
	write_op(" rrr: ", data->operation[RRR]);
	ft_putstr_fd("\n", 2);
}

void	write_bench(t_data *data, double disorder)
{
	write_bench_disorder(disorder);
	write_bench_strategy(data);
	write_bench_total_ops(data);
	write_bench_ops(data);
}
