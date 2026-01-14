/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_status.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:28:55 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 14:53:05 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

// 
void	write_status(t_status status, t_philo *philo)
{
	long	elapsed;

	if (booler_get(&philo->philo_mutex, &philo->is_full))
		return ;
	safe_the_mutex(&philo->table->write_mutex, LOCK);
	elapsed = get_time(MILISEC) - philo->table->start_sim;
	if ((status == FIRST_FORK_TAKEN 
		|| status == SECOND_FORK_TAKEN)
	&& !is_done(philo->table))
			printf("%ld %d has taken a fork\n", elapsed, philo->id);
	else if (status == EATING && !is_done(philo->table))
			printf("%ld %d is eating\n", elapsed, philo->id);
	else if (status == SLEEPING && !is_done(philo->table))
			printf("%ld %d is sleeping\n", elapsed, philo->id);
	else if (status == THINKING && !is_done(philo->table))
			printf("%ld %d is thinking\n", elapsed, philo->id);
	else if (status == DIED)
			printf("%ld %d died\n", elapsed, philo->id);
	safe_the_mutex(&philo->table->write_mutex, UNLOCK);
}
