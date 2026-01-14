/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   race.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 10:54:23 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/08 11:07:39 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	booler_set(t_mtx *mutex, bool *flag, bool value)
{
	safe_the_mutex(mutex, LOCK);
	*flag = value;
	safe_the_mutex(mutex, UNLOCK);
}

bool	booler_get(t_mtx *mutex, bool *flag)
{
	bool    value;

	safe_the_mutex(mutex, LOCK);
	value = *flag;
	safe_the_mutex(mutex, UNLOCK);
	return (value);
}

void	long_set(t_mtx *mutex, long *dest, long value)
{
	safe_the_mutex(mutex, LOCK);
	*dest = value;
	safe_the_mutex(mutex, UNLOCK);
}

long	long_get(t_mtx *mutex, long *num)
{
	long    res;

	res = 0;
	safe_the_mutex(mutex, LOCK);
	res = *num;
	safe_the_mutex(mutex, UNLOCK);
	return (res);
}

bool	is_done(t_table *table)
{
	return(booler_get(&table->table_mutex, &table->end_sim));
}