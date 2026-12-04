/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:55:00 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/04 22:19:59 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	rank_input(t_stack *stack)
{
	int	*ranked_tab;
	int	i;
	int	j;
	int	rank;

	ranked_tab = malloc(sizeof(int) * stack->size);
	if (!ranked_tab)
		return (1);
	i = 0;
	while (i < stack->size)
	{
		j = 0;
		rank = 0;
		while (j < stack->size)
		{
			if (stack->data[i] > stack->data[j])
				rank++;
			j++;
		}
		ranked_tab[i] = rank;
		i++;
	}
	free(stack->data);
	stack->data = ranked_tab;
	return (0);
}
