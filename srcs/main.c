/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 08:51:00 by basianno          #+#    #+#             */
/*   Updated: 2026/12/04 22:11:12 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main()
{
	t_data data;
	int i = 0;

	ft_bzero(&data, sizeof(t_data));
	data.a.data = malloc(sizeof(int) * 6);
	if (!data.a.data)
		return (1);
	data.b.data = malloc(sizeof(int) * 6);
	if (!data.b.data)
		return (free(data.a.data), 1);
	data.a.data[0] = -64324;
	data.a.data[1] = 543;
	data.a.data[2] = 5;
	data.a.data[3] = -34343;
	data.a.data[4] = 34;
	data.a.data[5] = 1;
	data.a.size = 6;
	rank_input(&data.a);
	double disorder = disorder_check(&data.a);
	print_stacks(&data);
	sa(&data);
	print_stacks(&data);
	pb(&data);
	pb(&data);
	pb(&data);
	print_stacks(&data);
	rr(&data);
	print_stacks(&data);
	rrr(&data);
	print_stacks(&data);
	sa(&data);
	print_stacks(&data);
	pa(&data);
	pa(&data);
	pa(&data);
	print_stacks(&data);
	ft_printf("disorder -> %d\n", (int)(disorder * 10000));
	write_bench_disorder(disorder);
	while (i < OP_COUNT)
	{
		ft_printf("Operations : %d\n", data.operation[i]);
		i++;
	}
	free_all(&data);
	return (0);
}
