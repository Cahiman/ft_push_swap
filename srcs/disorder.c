/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:41:07 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 16:03:19 by yboutakh         ###   ########.fr       */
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
