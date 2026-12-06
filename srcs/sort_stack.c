/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:12:30 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 16:15:49 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_stack(t_data *data)
{
	if (data->strategy == ADAPTIVE)
		sort_adaptive(data);
	else
	{
		data->used = data->strategy;
		if (data->strategy == SIMPLE)
			sort_simple(data);
		else if (data->strategy == MEDIUM)
			sort_medium(data);
		else if (data->strategy == COMPLEX)
			sort_complex(data);
	}
}
