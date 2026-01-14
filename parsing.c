/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 13:47:44 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 18:53:55 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool is_space(char c)
{
	if (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r')
		return (true);
	return (false);
}

static bool is_digit(char c)
{
	return (c >= '0' && c <='9');
}

static char *is_valid(char *str)
{
	int	size; 
	char *num;
	int	i;

	size = 0;
	i = 0;
	while (is_space(str[i]))
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
		putstr_fd("Error Negative Number\n", STDERR_FILENO);
	if (!is_digit(str[i]))
		putstr_fd("Not a Digit\n", STDERR_FILENO);
	num = str + i;
	while (is_digit(str[i]))
	{
		size++;
		i++;
	}
	if (size > 10)
		putstr_fd("Not an int\n", STDERR_FILENO);
	return (num);
}

static long atolong(char *str)
{
	long    num;
	
	num = 0;
	str = is_valid(str);
	while (is_digit(*str))
		num = (num * 10) + (*str++ - 48);
    printf("num: %ld\n", num);
	if (num >= INT_MAX)
		putstr_fd("Not an Int\n", STDERR_FILENO);
        return (-1);
	return (num);
	
}
void	get_info(t_table *table, char **av)
{
	table->philo_nbr = atolong(av[1]);
	table->time_to_die = atolong(av[2]) * 1e3; //milisec conversion
	table->time_to_eat = atolong(av[3]) * 1e3;
	table->time_to_sleep = atolong(av[4]) * 1e3;
	if (table->time_to_die < 6*1e3
	|| table->time_to_eat < 6*1e3
	|| table->time_to_sleep < 6*1e3)
		putstr_fd("Timestamps must be greater than 60ms\n", STDERR_FILENO);
	if (av[5])
		table->max_meals = atolong(av[5]);
	else
		table->max_meals = -1;
	
}