/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_function.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adamgallot <adamgallot@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/07 10:50:59 by adamgallot        #+#    #+#             */
/*   Updated: 2026/01/12 19:44:24 by adamgallot       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*safe_the_malloc(size_t bytes)
{
	void	*ret;

	ret = malloc(bytes);
	if (ret == NULL)
	{
		free(ret);
		putstr_fd("Malloc Error\n", STDERR_FILENO);
	}
	return (ret);
}

static void handle_error_mutex(int status, t_handler handler)
{
	if (status == 0)
		return ;
	if (status == EINVAL && (handler == LOCK || handler == UNLOCK))
		putstr_fd("The value is invalid\n", STDERR_FILENO);
	else if (EDEADLK == status)
		putstr_fd("Deadlock if the thread blocked is waiting for mutex\n", 2);
	else if (status == EPERM)
		putstr_fd("Not a hold on a mutex\n", STDERR_FILENO);
	else if (status == ENOMEM)
		putstr_fd("We can not allocate more memory\n", STDERR_FILENO);
	else if (status == EBUSY)
		putstr_fd("Mutex is locked\n", 2);

}

void	safe_the_mutex(t_mtx *mutex, t_handler handler)
{
	if (handler == LOCK)
		handle_error_mutex(pthread_mutex_lock(mutex), handler);
	else if (handler == UNLOCK)
		handle_error_mutex(pthread_mutex_unlock(mutex), handler);
	else if (handler == INIT)
		handle_error_mutex(pthread_mutex_init(mutex, NULL), handler);
	else if (handler == TOZ)
		handle_error_mutex(pthread_mutex_destroy(mutex), handler);
	else
		putstr_fd("Wrong Flag for mutex Handling\n", STDERR_FILENO);
}

static void handle_error_thread(int status, t_handler handler)
{
	if (status == 0)
		return ;
	if (status == EAGAIN)
		putstr_fd("Could not create an other thread\n", STDERR_FILENO);
	else if (status == EPERM)
		putstr_fd("Not have the permissions\n", STDERR_FILENO);
	else if (status == EINVAL && handler == CREATE)
		putstr_fd("Invalid value \n", 2);
	else if (status == EINVAL && (handler == DETACHE || handler == JOIN))
		putstr_fd("Thread is not joinable\n", STDERR_FILENO);
	else if (status == ESRCH)
		putstr_fd("No thread found\n", STDERR_FILENO);
	else if (status == EDEADLK)
		putstr_fd("Deadlock detected on a calling thread", 2);
}

void	save_the_thread(pthread_t *thread, void *(*bla)(void *), void *data, t_handler handler)
{
	if (handler == CREATE)
		handle_error_thread(pthread_create(thread, NULL, bla, data), handler);
	else if (handler == JOIN)
		handle_error_mutex(pthread_join(*thread, NULL), handler);
	else if (handler == DETACHE)
		handle_error_thread(pthread_detach(*thread), handler);
	else 
		putstr_fd("Wrong code value\n", STDERR_FILENO); 

}