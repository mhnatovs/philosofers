/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 16:21:15 by mhnatovs          #+#    #+#             */
/*   Updated: 2025/12/27 16:21:18 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_last_meal_time(t_table *table, int i)
{
	long	last_meal;

	pthread_mutex_lock(&table->meal_mutex);
	last_meal = table->philos[i].last_meal_time;
	pthread_mutex_unlock(&table->meal_mutex);
	return (last_meal);
}

int	announce_death(t_table *table, int i, long current_time)
{
	pthread_mutex_lock(&table->dead_mutex);
	if (!table->someone_died && !table->all_eat_enough)
	{
		table->someone_died = 1;
		pthread_mutex_unlock(&table->dead_mutex);
		pthread_mutex_lock(&table->print_mutex);
		printf("%lu %d died\n",
			current_time - table->start_time,
			table->philos[i].id);
		pthread_mutex_unlock(&table->print_mutex);
		return (1);
	}
	pthread_mutex_unlock(&table->dead_mutex);
	return (1);
}

int	check_death(t_table *table)
{
	int		i;
	long	current_time;
	long	time_since_meal;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		current_time = timestamp_in_ms();
		time_since_meal = current_time
			- get_last_meal_time(table, i);
		if (time_since_meal >= table->time_to_die)
			return (announce_death(table, i, current_time));
		i++;
	}
	return (0);
}

int	check_all_ate(t_table *table)
{
	int	i;
	int	all_ate;

	if (table->has_to_eat == -1)
		return (0);
	i = 0;
	all_ate = 1;
	while (i < table->number_of_philosophers)
	{
		pthread_mutex_lock(&table->meal_mutex);
		if (table->philos[i].meals_eaten < table->has_to_eat)
			all_ate = 0;
		pthread_mutex_unlock(&table->meal_mutex);
		if (!all_ate)
			break ;
		i++;
	}
	if (all_ate)
	{
		pthread_mutex_lock(&table->dead_mutex);
		table->all_eat_enough = 1;
		pthread_mutex_unlock(&table->dead_mutex);
		return (1);
	}
	return (0);
}

int	check_simulation_end(t_table *table)
{
	int	result;

	pthread_mutex_lock(&table->dead_mutex);
	result = (table->someone_died || table->all_eat_enough);
	pthread_mutex_unlock(&table->dead_mutex);
	return (result);
}
