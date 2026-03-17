/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 17:57:32 by mhnatovs          #+#    #+#             */
/*   Updated: 2026/01/11 16:55:25 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	ft_atol(const char *str)
{
	int		i;
	long	res;
	int		sign;

	sign = 1;
	i = 0;
	res = 0;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' && str[i + 1] != '-')
		i++;
	if (str[i] == '-')
	{
		sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (res > 2147483647 / 10)
			return (2147483648);
		res = res * 10 + (str[i] - '0');
		i++;
	}
	return (res * sign);
}

static int	argv_is_number(char *arr)
{
	int	i;

	if (!arr ||!arr[0])
		return (0);
	i = 0;
	while (arr[i])
	{
		if (!(arr[i] >= '0' && arr[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

static int	check_arg_if_num(char **argv, int argc)
{
	int	i;

	i = 1;
	while (i <= 4)
	{
		if (!argv_is_number(argv[i]))
		{
			if (i == 1)
				return (write(2, "Error: Invalid philosophers number\n", 35), 1);
			else if (i == 2)
				return (write(2, "Error: Invalid time to die\n", 27), 1);
			else if (i == 3)
				return (write(2, "Error: Invalid time to eat\n", 27), 1);
			else if (i == 4)
				return (write(2, "Error: Invalid time to sleep\n", 29), 1);
		}
		i++;
	}
	if (argc == 6 && !argv_is_number(argv[5]))
		return (write(2, "Error: Invalid number of times to eat\n", 40), 1);
	return (0);
}

int	valid_argvs(char **argv, int argc)
{
	long	n;

	if (check_arg_if_num(argv, argc) == 1)
		return (1);
	n = ft_atol(argv[1]);
	if (n <= 0 || n > 2147483647)
		return (write(2, "Error: Invalid philosophers number\n", 35), 1);
	n = ft_atol(argv[2]);
	if (n <= 0 || n > 2147483647)
		return (write(2, "Error: Invalid time to die\n", 27), 1);
	n = ft_atol(argv[3]);
	if (n <= 0 || n > 2147483647)
		return (write(2, "Error: Invalid time to eat\n", 27), 1);
	n = ft_atol(argv[4]);
	if (n <= 0 || n > 2147483647)
		return (write(2, "Error: Invalid time to sleep\n", 29), 1);
	if (argc == 6)
	{
		n = ft_atol(argv[5]);
		if (n < 0 || n > 2147483647)
			return (write(2, "Error: Invalid number of times to eat\n", 39), 1);
	}
	return (0);
}
