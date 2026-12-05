/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:22:50 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/05 16:22:40 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_data *data)
{
	int	max;

	max = find_max(&data->a);
	if (max == 0)
		ra(data);
	else if (max == 1)
		rra(data);
	if (data->a.data[0] > data->a.data[1])
		sa(data);
}

void	push_mins(t_data *data)
{
	int	min;

	while (data->a.size > 3)
	{
		min = find_min(&data->a);
		if (min <= data->a.size - min)
		{
			while (min > 0)
			{
				ra(data);
				min--;
			}
		}
		else
		{
			while (min < data->a.size)
			{
				rra(data);
				min++;
			}
		}
		pb(data);
	}
}

void	sort_five(t_data *data)
{
	push_mins(data);
	sort_three(data);
	while (data->b.size > 0)
		pa(data);
}
