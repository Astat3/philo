/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 11:15:35 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 15:28:04 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	wait_for_ready(t_table *table)
{
	while (!booler_get(&table->table_mutex, &table->all_thread_ready))
	;//spin wait
	
}

// Monitor busy wait until all threads are running

void all_are_running(t_table *table)
{
	long    running;
	running = 0;
	while (running < table->philo_nbr)
	{
		running = long_get(&table->table_mutex, &table->num_theards_running);
	}
}

void	increase_long(t_mtx *mutex, long *dest)
{
	safe_the_mutex(mutex, LOCK);
	(*dest)++;
	safe_the_mutex(mutex, UNLOCK);
}

bool	monitor_are_running(t_mtx *mutex, long *table, long philo_nbr)
{
	bool res; 
	res = false;
	safe_the_mutex(mutex, LOCK);
	if(*table >= philo_nbr)
		res = true;
	safe_the_mutex(mutex, UNLOCK);
	return (res);
}

//trying to make the system more fair for odd/even philosophers
void	desync_philo(t_philo *philo)
{
	if (philo->id % 2 == 0)
		usleep(100);
}