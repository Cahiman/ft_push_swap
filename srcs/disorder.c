/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:41:07 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/02 15:58:34 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	disorder_check(const t_stack *stack)
{
	int	i;
	int	j;
	int	inversions;
	int	pairs;

	if (stack->size == 0 || stack->size == 1)
		return (0);
	else
		pairs = stack->size * (stack->size - 1) / 2;
	i = 0;
	inversions = 0;
	while (i < stack->size - 1)
	{
		j = i + 1;
		while (j < stack->size)
		{
			if (stack->data[i] > stack->data[j])
				inversions++;
			j++;
		}
		i++;
	}
	return ((double)inversions / pairs);
}

void	write_bench_disorder(double disorder)
{
	int	integer;
	int	decimal;
	int	int_disorder;

	ft_putstr_fd("[bench] disorder: ", 2);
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
