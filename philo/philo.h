/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:56:42 by mhnatovs          #+#    #+#             */
/*   Updated: 2026/01/11 16:41:34 by mhnatovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <pthread.h>
# include <stdio.h>
# include <sys/time.h>
# include <string.h>
# include <stdlib.h>

typedef struct s_philosopher	t_philosopher;

typedef struct s_table
{
	pthread_mutex_t	*forks;
	int				number_of_philosophers;
	long			time_to_eat;
	long			time_to_sleep;
	long			time_to_die;
	int				has_to_eat;
	long			start_time;
	int				someone_died;
	int				all_eat_enough;
	long			last_print_time;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	dead_mutex;
	pthread_mutex_t	meal_mutex;
	t_philosopher	*philos;
	pthread_t		monitor_thread;
}	t_table;

typedef struct s_philosopher
{
	int				id;
	long			last_meal_time;
	int				meals_eaten;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_table			*table;
}	t_philosopher;

int				valid_argvs(char **argv, int argc);
long			timestamp_in_ms(void);
int				init_table(t_table *x, char **arr);
long			ft_atol(const char *str);
void			*routine(void *arg);
t_philosopher	*init_philosophers(t_table *x);
void			*m_routine(void *arg);
void			mutex_protected_print(t_philosopher *p, char *s);
void			ph_eats(t_philosopher *ph);
void			ph_thinks(t_philosopher *ph);
void			ph_sleeps(t_philosopher *ph);
void			takes_forks(t_philosopher *ph);
void			put_down_fork(t_philosopher *phil);
int				check_death(t_table *table);
int				check_simulation_end(t_table *table);
int				check_all_ate(t_table *table);
void			destroy_and_free(t_table *table);
void			precise_think_sleep(t_philosopher *phil, long think_time);
long			get_last_meal_time(t_table *table, int i);
int				announce_death(t_table *table, int i, long current_time);

#endif