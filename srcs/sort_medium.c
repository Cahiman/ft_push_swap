/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:57:49 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/05 22:35:42 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_sqrt(int n)
{
	int	k;

	k = 1;
	while (k * k < n)
		k++;
	return (k);
}

void	push_chunks(t_data *data)
{
	int	chunk;
	int	limit;

	chunk = ft_sqrt(data->a.size);
	limit = chunk;
	while (data->a.size != 0)
	{
		if (data->a.data[0] < limit)
			pb(data);
		else
			ra(data);
		if (data->b.size == limit)
			limit += chunk;
	}
}

void	push_back_max(t_data *data)
{
	int	max;

	while (data->b.size != 0)
	{
		max = find_max(&data->b);
		if (max <= data->b.size - max)
		{
			while (max > 0)
			{
				rb(data);
				max--;
			}
		}
		else
		{
			while (max < data->b.size)
			{
				rrb(data);
				max++;
			}
		}
		pa(data);
	}
}

void	sort_medium(t_data *data)
{
	push_chunks(data);
	push_back_max(data);
}
