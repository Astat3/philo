/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 16:12:07 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 15:28:04 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHER_H
#define PHILOSOPHER_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h> 
#include <stdbool.h>
#include <limits.h>
#include <errno.h>
typedef pthread_mutex_t t_mtx;

typedef struct s_philo	t_philo;

typedef	struct s_fork
{
	t_mtx	fork;
	int		fork_id;
}				t_fork;


typedef struct s_table
{
	long	philo_nbr;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	long	max_meals;
	long    num_theards_running;
	long	start_sim;
	bool	end_sim;
	bool 	all_thread_ready;
	t_mtx	table_mutex;
	t_mtx   write_mutex;
	t_fork	*fork; 
	t_philo *philo;
	pthread_t monitor;
}t_table;




typedef struct s_philo
{
	int		id;
	long	meals_count;
	bool	is_full;
	long	when_last_meal;
	t_fork	*first_fork;
	t_fork	*second_fork;
	pthread_t thread_id;
	t_table	*table;
	t_mtx   philo_mutex;
}			t_philo;


typedef enum e_handler
{
	LOCK,
	UNLOCK,
	INIT,
	TOZ,
	CREATE,
	JOIN,
	DETACHE,
}	t_handler;

typedef enum e_status
{
	EATING,
	SLEEPING,
	THINKING,
	FIRST_FORK_TAKEN,
	SECOND_FORK_TAKEN,
	DIED,
}t_status;

typedef enum e_time_code
{
	SEC,
	MILISEC,
	MICROSEC,
}t_time_code;

// Utils
void	putstr_fd(char *str, int fd);
long	get_time(t_time_code code);
//utils function
void	*safe_the_malloc(size_t bytes);
void	save_the_thread(pthread_t *thread, void *(*bla)(void *), void *data, t_handler handler);
void	safe_the_mutex(t_mtx *mutex, t_handler handler);
//parsing
void    get_info(t_table *table, char **av);

//init
void	init_table(t_table *table);

//avoid data races
void	booler_set(t_mtx *mutex, bool *flag, bool value);
bool	booler_get(t_mtx *mutex, bool *flag);
void	long_set(t_mtx *mutex, long *dest, long value);
long	long_get(t_mtx *mutex, long *num);
bool	is_done(t_table *table);

//sync
void	wait_for_ready(t_table *table);
void	increase_long(t_mtx *mutex, long *dest);
bool	monitor_are_running(t_mtx *mutex, long *table, long philo_nbr);
void	all_are_running(t_table *table);

void think(t_philo *philo, bool presim);
void	desync_philo(t_philo *philo);
//status
void	write_status(t_status status, t_philo *philo);
//dinner
void start_dinner(t_table *table);
void	real_usleep(long usec, t_table *table);
//monitoring
void	*monitoring_dinner(void *data);

 void clean_the_table(t_table *table);
#endif