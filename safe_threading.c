/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_threading.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:16:03 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/07/28 15:54:24 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*safe_malloc(size_t size)
{
	void	*sm;

	sm = malloc(size);
	if (!sm)
		return (NULL);
	return (sm);
}

void	hundle_mutex_errors(int status, t_mutex_code code)
{
	if (status == 0)
		return ;
	else if ((status == EINVAL) && (code == INIT || code == DESTROY))
		error_exit("The value specified by attr is invalid.\n");
	else if ((status == EINVAL) && (code == LOCK || code == UNLOCK))
		error_exit("The value specified by mutex does not refer to an  \
			initialized mutex object.\n");
	else if (status == EAGAIN && code == INIT)
		error_exit("The system lacked the necessary resources \
			(other than memory) to initialize another mutex.\n");
	else if (status == EAGAIN)
		error_exit("The mutex could not be acquired because the maximum \
			number of recursive locks for mutex has been exceeded.\n");
	else if (status == ENOMEM)
		error_exit("Insufficient memory exists to initialize the mutex.\n");
	else if (status == EBUSY && code == INIT)
		error_exit("The implementation has detected an attempt to reinitialize the object referenced \
			by mutex,a previously initialized, \
			but not yet destroyed, mutex.\n");
	else if (status == EBUSY && code == DESTROY)
		error_exit("The implementation has detected an attempt to destroy the object referenced by mutex \
			while it is locked or referenced (for example, while being used in a pthread_cond_timedwait() \
			or pthread_cond_wait()) by another thread.\n");
	else if (status == EPERM && code == INIT)
		error_exit("The caller does not have the privilege \
			to perform the operation.\n");
	else if (status == EPERM)
		error_exit("The current thread does not own the mutex.\n");
	else if (status == EDEADLK)
		error_exit("The current thread already owns the mutex.\n");
}

void	safe_mutex(pthread_mutex_t *mutex, t_mutex_code code)
{
	if (code == INIT)
		hundle_mutex_errors(pthread_mutex_init(mutex, NULL), INIT);
	else if (code == LOCK)
		hundle_mutex_errors(pthread_mutex_lock(mutex), LOCK);
	else if (code == UNLOCK)
		hundle_mutex_errors(pthread_mutex_unlock(mutex), UNLOCK);
	else if (code == DESTROY)
		hundle_mutex_errors(pthread_mutex_destroy(mutex), DESTROY);
	else
		error_exit("Wrong code for Mutex, choose between: INIT, LOCK, UNLOCK, \
				DESTROY.\n");
}

void	handle_pthread_errors(int status, t_thread_code code)
{
	if (status == 0)
		return ;
	else if (status == EAGAIN && code == CREATE)
		error_exit("Insufficient resources to create another thread.\n");
	else if (status == EINVAL && code == CREATE)
		error_exit("Invalid settings in attr.\n");
	else if (status == EINVAL && code == JOIN)
		error_exit("thread is not a joinable thread.\n");
	else if (status == EINVAL && code == DETACH)
		error_exit("thread is not a joinable thread.\n");
	else if (status == EPERM)
		error_exit("No permission to set the scheduling policy \
			and parameters specified in attr.\n");
	else if (status == EDEADLK)
		error_exit("A deadlock was detected (e.g., \
				two threads tried to join with each other); or \
				thread specifies the calling thread.\n");
	else if ((status == ESRCH) && (code == JOIN || code == DETACH))
		error_exit("No thread with the ID thread could be found.\n");
}

void	safe_pthread(pthread_t *thread, void *(*fo)(void *), void *data,
		t_thread_code code)
{
	if (code == CREATE)
		handle_pthread_errors(pthread_create(thread, NULL, fo, data), CREATE);
	else if (code == JOIN)
		handle_pthread_errors(pthread_join(*thread, NULL), JOIN);
	else if (code == DETACH)
		handle_pthread_errors(pthread_detach(*thread), DETACH);
	else
		error_exit("Wrong code for Thread, choose between: CREATE, JOIN, \
				DETACH");
}
