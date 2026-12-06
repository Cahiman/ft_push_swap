/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:31:11 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 15:04:42 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_max_bits(t_data *data)
{
	int	max;
	int	bits;

	bits = 0;
	max = data->a.size - 1;
	while ((max >> bits) != 0)
		bits++;
	return (bits);
}

void	radix_pass_b(t_data *data, int k)
{
	int	i;
	int	nb;

	nb = data->b.size;
	i = 0;
	while (i < nb)
	{
		if (((data->b.data[0] >> k) & 1) == 1)
			pa(data);
		else
			rb(data);
		i++;
	}
}

void	radix_pass_a(t_data *data, int k)
{
	int	i;
	int	na;

	na = data->a.size;
	i = 0;
	while (i < na)
	{
		if (((data->a.data[0] >> k) & 1) == 0)
			pb(data);
		else
			ra(data);
		i++;
	}
}

void	sort_complex(t_data *data)
{
	int	bits;
	int	k;

	if (disorder_check(&data->a) == 0)
		return ;
	bits = get_max_bits(data);
	k = 0;
	while (k < bits)
	{
		radix_pass_b(data, k);
		radix_pass_a(data, k);
		k++;
	}
	while (data->b.size != 0)
		pa(data);
}
