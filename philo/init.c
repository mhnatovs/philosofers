/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 17:53:15 by mhnatovs          #+#    #+#             */
/*   Updated: 2025/12/27 16:18:02 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_param(t_table *x, char **arr)
{
	x->number_of_philosophers = ft_atol(arr[1]);
	x->time_to_die = ft_atol(arr[2]);
	x->time_to_eat = ft_atol(arr[3]);
	x->time_to_sleep = ft_atol(arr[4]);
	if (arr[5])
		x->has_to_eat = ft_atol(arr[5]);
	else
		x->has_to_eat = -1;
	x->someone_died = 0;
	x->all_eat_enough = 0;
	x->last_print_time = 0;
}

int	init_table(t_table *x, char **arr)
{
	int	i;

	i = 0;
	init_param(x, arr);
	x->forks = malloc(sizeof(pthread_mutex_t) * x->number_of_philosophers);
	if (!x->forks)
		return (1);
	while (i < x->number_of_philosophers)
	{
		if (pthread_mutex_init(&x->forks[i], NULL) != 0)
			return (1);
		i++;
	}
	if (pthread_mutex_init(&x->print_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&x->dead_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&x->meal_mutex, NULL) != 0)
		return (1);
	x->start_time = timestamp_in_ms();
	return (0);
}

t_philosopher	*init_philosophers(t_table *x)
{
	int				i;
	t_philosopher	*phil;

	i = 0;
	phil = malloc(sizeof(t_philosopher) * x->number_of_philosophers);
	if (!phil)
		return (NULL);
	while (i < x->number_of_philosophers)
	{
		phil[i].id = i + 1;
		phil[i].last_meal_time = timestamp_in_ms();
		phil[i].meals_eaten = 0;
		phil[i].table = x;
		phil[i].left_fork = &x->forks[i];
		phil[i].right_fork = &x->forks[(i + 1) % x->number_of_philosophers];
		i++;
	}
	return (phil);
}

void	destroy_and_free(t_table *table)
{
	int	i;

	i = 0;
	if (table->forks)
	{
		while (i < table->number_of_philosophers)
		{
			pthread_mutex_destroy(&table->forks[i]);
			i++;
		}
		free(table->forks);
	}
	pthread_mutex_destroy(&table->print_mutex);
	pthread_mutex_destroy(&table->dead_mutex);
	pthread_mutex_destroy(&table->meal_mutex);
	if (table->philos)
		free(table->philos);
}
