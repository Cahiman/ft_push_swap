/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:23:22 by basianno          #+#    #+#             */
/*   Updated: 2026/12/03 22:24:01 by basianno         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_valid_number(char *str)
{
	int	i;
	int	len;

	len = ft_strlen(str);
	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (ft_isdigit(str[i]) == 0)
		return (0);
	while (ft_isdigit(str[i]) == 1)
		i++;
	if (len == i)
		return (1);
	return (0);
}

int	args_atoi(char *str, int *result)
{
	long	res;
	long	sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + str[i] - '0';
		if ((res > 2147483647 && sign == 1) || (res > 2147483648 && sign == -1))
			return (0);
		i++;
	}
	*result = res * sign;
	return (1);
}

int	check_no_doublons(t_stack *stack, int nbr)
{
	int i;

	i = 0;
	while (i < stack->size)
	{
		if (nbr == stack->data[i])
			return (0);
		i++;
	}
	return (1);
}
