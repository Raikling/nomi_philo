/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:20:43 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/07/29 12:25:17 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	error_exit(char *error)
{
	printf("%s\n", error);
	exit(EXIT_FAILURE);
}

long	get_current_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		error_exit("gettimeofday() error");
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

bool	sim_finished(t_data *data)
{
	bool	finished;

	finished = false;
	safe_mutex(&data->sim_lock, LOCK);
	if (data->end_sim)
		finished = true;
	safe_mutex(&data->sim_lock, UNLOCK);
	return (finished);
}

void	pick_up_right_fork_first(t_philo *philo)
{
	safe_mutex(&philo->right_fork->fork, LOCK);
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d has taken a fork\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
	safe_mutex(&philo->left_fork->fork, LOCK);
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d has taken a fork\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
}

void	pick_up_left_fork_first(t_philo *philo)
{
	safe_mutex(&philo->left_fork->fork, LOCK);
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d has taken a fork\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
	safe_mutex(&philo->right_fork->fork, LOCK);
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d has taken a fork\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
}
