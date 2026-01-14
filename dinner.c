/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 10:37:24 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 15:28:04 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"


//eat routine 
//grab the fork than eat
// if bool full
// release the fork and exit
// 
void	think(t_philo *philo, bool presim)
{
	long	think_time;

	write_status(THINKING, philo);
	if (presim)
		return ;
	// For odd number of philosophers, add thinking delay
	// This creates fairness by giving others time to grab forks
	if (philo->table->philo_nbr % 2 != 0)
	{
		think_time = (philo->table->time_to_eat * 2) - philo->table->time_to_sleep;
		if (think_time > 0)
			real_usleep(think_time * 0.5, philo->table);
	}
}

static void	*alone(void *arg)
{
	t_philo *philo;

	philo = (t_philo *)arg;
	wait_for_ready(philo->table);
	long_set(&philo->philo_mutex, &philo->when_last_meal,
		get_time(MILISEC));
	increase_long(&philo->table->table_mutex, &philo->table->num_theards_running);
	write_status(FIRST_FORK_TAKEN, philo);
	while (!is_done(philo->table))
		usleep(200);
	return (NULL);
}

static void eat(t_philo *philo)
{
	safe_the_mutex(&philo->first_fork->fork, LOCK);
	write_status(FIRST_FORK_TAKEN, philo);
	safe_the_mutex(&philo->second_fork->fork, LOCK);
	write_status(SECOND_FORK_TAKEN, philo);
	long_set(&philo->philo_mutex, &philo->when_last_meal,
		get_time(MILISEC));
	philo->meals_count++;
	write_status(EATING, philo);
	real_usleep(philo->table->time_to_eat, philo->table);
	if (philo->table->max_meals > 0
		&& philo->meals_count == philo->table->max_meals)
		booler_set(&philo->philo_mutex, &philo->is_full, true);
	safe_the_mutex(&philo->first_fork->fork, UNLOCK);
	safe_the_mutex(&philo->second_fork->fork, UNLOCK);
}

void	*routine(void *data)
{
	t_philo *philo;

	philo = (t_philo *)data;
	wait_for_ready(philo->table);
	long_set(&philo->philo_mutex, &philo->when_last_meal, get_time(MILISEC));
	increase_long(&philo->table->table_mutex, &philo->table->num_theards_running);
	desync_philo(philo);
	while (!is_done(philo->table))
	{
		if (booler_get(&philo->philo_mutex, &philo->is_full))
			break ;
		//eat
		eat(philo);
		write_status(SLEEPING, philo);
		real_usleep(philo->table->time_to_sleep, philo->table);
		think(philo, false);
	}
	return (NULL);
}


void start_dinner(t_table *table)
{
	int i;
	//t_philo *philo;

	i = -1;
	if (table->max_meals == 0)
		return ;
	else if (table->philo_nbr == 1)
		save_the_thread(&table->philo[0].thread_id, alone, &table->philo[0], CREATE);
	else
	{
		while (++i < table->philo_nbr)
			save_the_thread(&table->philo[i].thread_id, routine, &table->philo[i], CREATE);       
	}
	//monitor thread
	save_the_thread(&table->monitor, monitoring_dinner, table, CREATE);
	table->start_sim = get_time(MILISEC);
	
	booler_set(&table->table_mutex, &table->all_thread_ready, true);
	//wait for all threads to end
	i = -1;
	while (++i < table->philo_nbr)
		save_the_thread(&table->philo[i].thread_id, NULL, NULL, JOIN);
	booler_set(&table->table_mutex, &table->end_sim, true);
	save_the_thread(&table->monitor, NULL, NULL, JOIN);
	
}
