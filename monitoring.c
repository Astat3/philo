/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:48:08 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/12 21:10:44 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool is_died(t_philo *philo)
{
	long elapsed;
	long to_die;
	
	elapsed = get_time(MILISEC) - long_get(&philo->philo_mutex, &philo->when_last_meal);
	to_die = philo->table->time_to_die / 1e3 ;
	if (elapsed >= to_die)
		return (true);
	return (false); 
}
void	*monitoring_dinner(void *data)
{
	int i;
	t_table	*table;

	table = (t_table *)data;
	//spinlock until all threads are running
	while (!monitor_are_running(&table->table_mutex,
			&table->num_theards_running, table->philo_nbr))
		;
	while (!is_done(table))
	{
		i = -1;
		while(++i < table->philo_nbr)
		{
			if (is_died(table->philo + i))
			{
				booler_set(&table->table_mutex, &table->end_sim, true);
				write_status(DIED, table->philo + i);
				return (NULL);
			}
		}
	}
	return (NULL);
}
