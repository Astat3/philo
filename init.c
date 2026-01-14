/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/07 10:49:13 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 15:28:04 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	whos_fork(t_philo *philo, t_fork *fork, int index)
{
	int	philo_nbr;

	philo_nbr = philo->table->philo_nbr;
	if (philo->id % 2 == 0)
	{
		philo->first_fork = &fork[index];
		philo->second_fork = &fork[(index + 1) % philo_nbr];
	}
	else
	{
		philo->first_fork = &fork[(index + 1) % philo_nbr];
		philo->second_fork = &fork[index];
	}
}


static void	philo_init(t_table *table)
{
	int	i;
	t_philo *philo;

	i = -1;
	while (++i < table->philo_nbr)
	{
		philo = table->philo + i;
		philo->id = i + 1;
		philo->is_full = false;
		philo->meals_count = 0;
		philo->when_last_meal = 0;
		philo->table = table;
		safe_the_mutex(&philo->philo_mutex, INIT);
		whos_fork(philo, table->fork, i);
	}
	
}
//allocate memory and create the mutex
void	init_table(t_table *table)
{
	int	i;

	i = -1;	
	table->end_sim = false;
	table->all_thread_ready = false;
    table->num_theards_running = 0;
	table->philo = safe_the_malloc(sizeof(t_philo) * table->philo_nbr);
    safe_the_mutex(&table->table_mutex, INIT);
    safe_the_mutex(&table->write_mutex, INIT);
	table->fork = safe_the_malloc(sizeof(t_fork) * table->philo_nbr);
	while (++i < table->philo_nbr)
	{
		safe_the_mutex(&table->fork[i].fork, INIT);
		table->fork[i].fork_id = i;
	}
	philo_init(table);
}