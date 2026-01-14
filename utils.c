/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 14:59:22 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 15:28:04 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	putstr_fd(char *str, int fd)
{
	int	i;
	i = 0;
	while (str[i])
	{
		write(fd, str, 1);
		i++;
	}
	
}


long	get_time(t_time_code code)
{
	struct timeval  tv;
	if(gettimeofday(&tv, NULL))
		return(putstr_fd("gettimeofday error\n", 2), -1);
	if (SEC == code)
		return (tv.tv_sec + (tv.tv_usec / 1e6));
	else if (MILISEC == code)
		return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
	else if (MICROSEC == code)
		return ((tv.tv_sec * 1000000) + tv.tv_usec);
	else
	{
		putstr_fd("Wrong get time input\n", 2);
		return (-1);
	}
}

void	real_usleep(long usec, t_table *table)
{
	long	start;
	long	done;
	long    remaining;
	start = get_time(MICROSEC);
	
	while (get_time(MICROSEC) - start < usec)
	{
		if (is_done(table))
			break ;
		done = get_time(MICROSEC) - start;
		remaining = usec - done;
		if (remaining > 1e3)
			usleep(remaining / 2);
		else
		{
			//spinlock
			while(get_time(MICROSEC) - start < usec)
				;
		}
	}
}
 void clean_the_table(t_table *table)
{
	t_philo *philo;
	int 	i;

	i = -1;
	while(++i < table->philo_nbr)
	{
		philo = table->philo + i;
		safe_the_mutex(&philo->philo_mutex, TOZ);
	}
	safe_the_mutex(&table->write_mutex, TOZ);
	safe_the_mutex(&table->table_mutex, TOZ);
	free(table->fork);
	free(table->philo);
}