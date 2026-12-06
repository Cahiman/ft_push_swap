/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:31:11 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 14:48:29 by yboutakh         ###   ########.fr       */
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

void	radix_pass(t_data *data, int k, int size)
{
	int	i;

	i = 0;
	while (i < size)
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
	int	size;
	int	bits;
	int	k;

	if (disorder_check(&data->a) == 0)
		return ;
	size = data->a.size;
	bits = get_max_bits(data);
	k = 0;
	while (k < bits)
	{
		radix_pass(data, k, size);
		while (data->b.size != 0)
			pa(data);
		k++;
	}
}
