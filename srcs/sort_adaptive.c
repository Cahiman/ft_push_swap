/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:18:17 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 15:27:01 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_data *data)
{
	double	disorder;

	disorder = disorder_check(&data->a);
	if (disorder < 0.2)
	{
		data->used = SIMPLE;
		sort_simple(data);
	}
	else if (disorder < 0.5)
	{
		data->used = MEDIUM;
		sort_medium(data);
	}
	else
	{
		data->used = COMPLEX;
		sort_complex(data);
	}
}
