/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:22:50 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/05 16:41:06 by yboutakh         ###   ########.fr       */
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

void	sort_simple(t_data *data)
{
	if (disorder_check(&data->a) == 0)
		return ;
	push_mins(data);
	if (data->a.size == 3)
		sort_three(data);
	else if (data->a.size == 2 && data[0] > data[1]) // second condition not mandtory just to make it clear
		sa(data);
	while (data->b.size > 0)
		pa(data);
}
