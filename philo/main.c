/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:56:26 by mhnatovs          #+#    #+#             */
/*   Updated: 2026/01/11 17:27:18 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	create_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		if (pthread_create(&table->philos[i].thread,
				NULL, routine, &table->philos[i]) != 0)
			return (1);
		i++;
	}
	if (pthread_create(&table->monitor_thread, NULL, m_routine, table) != 0)
		return (1);
	return (0);
}

static void	join_threads(t_table *table)
{
	int	i;

	i = 0;
	pthread_join(table->monitor_thread, NULL);
	while (i < table->number_of_philosophers)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc < 5 || argc > 6)
		return (write(2, "Error: Invalid number of arguments\n", 35), 1);
	if (valid_argvs(argv, argc))
		return (1);
	if (init_table(&table, argv))
		return (write(2, "Error: init failed\n", 19), 1);
	table.philos = init_philosophers(&table);
	if (!table.philos)
	{
		destroy_and_free(&table);
		return (write(2, "Error: malloc failed\n", 21), 1);
	}
	if (create_threads(&table) != 0)
	{
		destroy_and_free(&table);
		return (write(2, "Error: threads didn't create\n", 29), 1);
	}
	join_threads(&table);
	destroy_and_free(&table);
	return (0);
}
