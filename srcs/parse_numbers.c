/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basianno <basianno@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:23:22 by basianno          #+#    #+#             */
/*   Updated: 2026/12/04 22:54:15 by basianno         ###   ########.fr       */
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
	int	i;

	i = 0;
	while (i < stack->size)
	{
		if (nbr == stack->data[i])
			return (0);
		i++;
	}
	return (1);
}

static void	fill_stack(t_data *data, char **tab)
{
	int	j;
	int	value;

	j = 0;
	while (tab[j])
	{
		if (is_valid_number(tab[j]) == 0)
			error_exit(data, tab);
		if (args_atoi(tab[j], &value) == 0)
			error_exit(data, tab);
		if (check_no_doublons(&data->a, value) == 0)
			error_exit(data, tab);
		data->a.data[data->a.size] = value;
		data->a.size++;
		j++;
	}
}

void	parse_numbers(int ac, char **av, int start, t_data *data)
{
	int		total_nbr;
	char	**tab;
	int		i;

	i = start;
	total_nbr = count_args(ac, av, start, data);
	data->a.data = malloc(sizeof(int) * total_nbr);
	data->b.data = malloc(sizeof(int) * total_nbr);
	if (!data->a.data || !data->b.data)
		error_exit(data, NULL);
	while (i < ac)
	{
		tab = ft_split(av[i], ' ');
		if (!tab)
			error_exit(data, NULL);
		fill_stack(data, tab);
		free_split(tab);
		i++;
	}
}
