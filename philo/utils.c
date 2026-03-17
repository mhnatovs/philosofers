/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 10:24:24 by mhnatovs          #+#    #+#             */
/*   Updated: 2026/01/11 16:33:57 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	timestamp_in_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	mutex_protected_print(t_philosopher *p, char *s)
{
	long	now;

	pthread_mutex_lock(&p->table->dead_mutex);
	if (!p->table->someone_died && !p->table->all_eat_enough)
	{
		now = timestamp_in_ms() - p->table->start_time;
		printf("%ld %d %s\n", now, p->id, s);
	}
	pthread_mutex_unlock(&p->table->dead_mutex);
}
