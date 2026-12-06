/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:42:02 by basianno          #+#    #+#             */
/*   Updated: 2026/12/04 18:57:34 by basianno         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	count_args(int ac, char **av, int start, t_data *data)
{
	int		total_args;
	int		i;
	int		j;
	char	**tab;

	i = start;
	total_args = 0;
	while (i < ac)
	{
		j = 0;
		tab = ft_split(av[i], ' ');
		if (!tab)
			error_exit(data, NULL);
		while (tab[j])
			j++;
		if (j < 1)
			error_exit(data, tab);
		total_args = total_args + j;
		free_split(tab);
		i++;
	}
	return (total_args);
}
