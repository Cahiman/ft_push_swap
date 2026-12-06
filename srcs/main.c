/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 08:51:00 by basianno          #+#    #+#             */
/*   Updated: 2026/12/06 18:37:15 by basianno         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int ac, char **av)
{
	t_data	data;
	int		start;
	int		rank;
	double	disorder;

	ft_bzero(&data, sizeof(t_data));
	start = parse_args(ac, av, &data);
	if (start == ac)
		return (0);
	parse_numbers(ac, av, start, &data);
	disorder = disorder_check(&data.a);
	rank = rank_input(&data.a);
	if (rank == 1)
		error_exit(&data, NULL);
	sort_stack(&data);
	if (data.bench == 1)
		write_bench(&data, disorder);
	free_all(&data);
	return (0);
}
