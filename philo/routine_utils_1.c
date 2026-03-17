/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils_1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 11:35:08 by mhnatovs          #+#    #+#             */
/*   Updated: 2025/12/27 16:22:19 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	takes_forks(t_philosopher *ph)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (ph->left_fork < ph->right_fork)
	{
		first = ph->left_fork;
		second = ph->right_fork;
	}
	else
	{
		first = ph->right_fork;
		second = ph->left_fork;
	}
	pthread_mutex_lock(first);
	mutex_protected_print(ph, "has taken a fork");
	pthread_mutex_lock(second);
	mutex_protected_print(ph, "has taken a fork");
}

void	put_down_fork(t_philosopher *phil)
{
	pthread_mutex_unlock(phil->left_fork);
	pthread_mutex_unlock(phil->right_fork);
}

void	ph_eats(t_philosopher *phil)
{
	long	eat_start;
	long	elapsed;

	pthread_mutex_lock(&phil->table->meal_mutex);
	phil->last_meal_time = timestamp_in_ms();
	eat_start = phil->last_meal_time;
	phil->meals_eaten++;
	pthread_mutex_unlock(&phil->table->meal_mutex);
	mutex_protected_print(phil, "is eating");
	while (1)
	{
		elapsed = timestamp_in_ms() - eat_start;
		if (elapsed >= phil->table->time_to_eat)
			break ;
		if (check_simulation_end(phil->table))
			break ;
		if (phil->table->time_to_eat - elapsed > 10)
			usleep(1000);
		else
			usleep(100);
	}
}

void	ph_sleeps(t_philosopher *phil)
{
	long	sleep_start;
	long	elapsed;

	mutex_protected_print(phil, "is sleeping");
	sleep_start = timestamp_in_ms();
	while (1)
	{
		elapsed = timestamp_in_ms() - sleep_start;
		if (elapsed >= phil->table->time_to_sleep)
			break ;
		if (check_simulation_end(phil->table))
			break ;
		if (phil->table->time_to_sleep - elapsed > 10)
			usleep(1000);
		else
			usleep(100);
	}
}

void	ph_thinks(t_philosopher *phil)
{
	long	think_time;

	mutex_protected_print(phil, "is thinking");
	think_time = 0;
	if (phil->table->number_of_philosophers == 1)
		return ;
	else if (phil->table->number_of_philosophers % 2 != 0)
	{
		think_time = (phil->table->time_to_eat * 2)
			- phil->table->time_to_sleep;
		if (think_time < 0)
			think_time = 0;
		if (think_time > phil->table->time_to_eat)
			think_time = phil->table->time_to_eat;
	}
	else
		think_time = 1;
	precise_think_sleep(phil, think_time);
}
