/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 16:14:51 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/13 14:32:43 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
//./philo [Nbr of philo] [time to die] [time to spleep] [max_meals[OPTIONNAL]]

int main(int ac, char **av)
{
	t_table table;

	if (ac == 5 || ac == 6)
	{
		get_info(&table, av);
        init_table(&table);
        start_dinner(&table);
		clean_the_table(&table); // ethier if max_meals is reached, or a philo died
	}
	else
	{
		printf("Errors\n");
		exit(EXIT_FAILURE);
	}
    return (0);
}