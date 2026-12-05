/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:22:50 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/05 15:36:42 by yboutakh         ###   ########.fr       */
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
