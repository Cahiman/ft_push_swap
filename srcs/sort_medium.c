/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:57:49 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 15:20:12 by yboutakh         ###   ########.fr       */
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

void	bring_closest(t_data *data, int limit)
{
	int	top;
	int	bottom;

	top = 0;
	while (data->a.data[top] >= limit)
		top++;
	bottom = data->a.size - 1;
	while (data->a.data[bottom] >= limit)
		bottom--;
	if (top <= data->a.size - bottom)
	{
		while (top > 0)
		{
			ra(data);
			top--;
		}
	}
	else
	{
		while (bottom < data->a.size)
		{
			rra(data);
			bottom++;
		}
	}
}

void	push_chunks(t_data *data)
{
	int	chunk;
	int	limit;

	chunk = 2 * ft_sqrt(data->a.size);
	limit = chunk;
	while (data->a.size != 0)
	{
		bring_closest(data, limit);
		pb(data);
		if (data->b.data[0] < limit - (chunk / 2))
			rb(data);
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
	if (disorder_check(&data->a) == 0)
		return ;
	push_chunks(data);
	push_back_max(data);
}
