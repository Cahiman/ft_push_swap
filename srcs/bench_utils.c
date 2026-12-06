/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yboutakh <yboutakh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:36:39 by yboutakh          #+#    #+#             */
/*   Updated: 2026/12/06 16:38:13 by yboutakh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	write_op(char *name, int count)
{
	ft_putstr_fd(name, 2);
	ft_putnbr_fd(count, 2);
}
