/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 12:50:22 by mhnatovs          #+#    #+#             */
/*   Updated: 2026/01/11 15:57:58 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	life_cycle(t_philosopher *phil)
{
	takes_forks(phil);
	if (check_simulation_end(phil->table))
	{
		put_down_fork(phil);
		return ;
	}
	ph_eats(phil);
	put_down_fork(phil);
	if (check_simulation_end(phil->table))
		return ;
	ph_sleeps(phil);
	if (check_simulation_end(phil->table))
		return ;
	ph_thinks(phil);
}

void	precise_think_sleep(t_philosopher *phil, long think_time)
{
	long	start;
	long	elapsed;

	if (think_time <= 0)
		return ;
	start = timestamp_in_ms();
	while (1)
	{
		elapsed = timestamp_in_ms() - start;
		if (elapsed >= think_time)
			break ;
		if (check_simulation_end(phil->table))
			break ;
		if (think_time - elapsed > 10)
			usleep(1000);
		else
			usleep(200);
	}
}

void	*routine(void *arg)
{
	t_philosopher	*phil;

	phil = (t_philosopher *)arg;
	if (phil->table->number_of_philosophers == 1)
	{
		mutex_protected_print(phil, "has taken a fork");
		while (!check_simulation_end(phil->table))
			usleep(500);
		return (NULL);
	}
	if (phil->table->number_of_philosophers % 2 != 0)
	{
		if (phil->id % 2 == 0)
			usleep(phil->table->time_to_eat * 1000);
	}
	else
	{
		if (phil->id % 2 == 0)
			usleep(1000);
	}
	while (!check_simulation_end(phil->table))
		life_cycle(phil);
	return (NULL);
}

void	*m_routine(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	usleep(5000);
	while (1)
	{
		if (check_death(table))
			return (NULL);
		if (check_all_ate(table))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
