/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophy_routines.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:15:55 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/08/14 16:38:45 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	pick_up_forks(t_philo *philo)
{
	if (philo->data->philo_nb == 1)
	{
		safe_mutex(&philo->left_fork->fork, LOCK);
		safe_mutex(&philo->data->print_lock, LOCK);
		if (!sim_finished(philo->data))
			printf("%ld %d has taken a fork\n", get_current_time_ms()
				- philo->data->start_time, philo->id);
		safe_mutex(&philo->data->print_lock, UNLOCK);
		return ;
	}
	if (philo->id % 2 != 0)
		usleep(1000);
	if (philo->id % 2 == 0)
		pick_up_right_fork_first(philo);
	else
		pick_up_left_fork_first(philo);
}

void	put_down_forks(t_philo *philo)
{
	if (philo->data->philo_nb == 1)
	{
		safe_mutex(&philo->left_fork->fork, UNLOCK);
		return ;
	}
	if (philo->id % 2 == 0)
	{
		safe_mutex(&philo->right_fork->fork, UNLOCK);
		safe_mutex(&philo->left_fork->fork, UNLOCK);
	}
	else
	{
		safe_mutex(&philo->left_fork->fork, UNLOCK);
		safe_mutex(&philo->right_fork->fork, UNLOCK);
	}
}

void	eat(t_philo *philo)
{
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d is eating\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
	safe_mutex(&philo->meal_lock, LOCK);
	philo->last_meal_time = get_current_time_ms();
	philo->meal_eaten++;
	if (philo->data->meal_required > 0
		&& philo->meal_eaten >= philo->data->meal_required)
		philo->is_full = true;
	safe_mutex(&philo->meal_lock, UNLOCK);
	usleep(philo->data->time_to_eat * 1000);
}

void	philo_sleep(t_philo *philo)
{
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d is sleeping\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
	ft_usleep(philo->data->time_to_sleep, philo->data);
}

void	think(t_philo *philo)
{
	safe_mutex(&philo->data->print_lock, LOCK);
	if (!sim_finished(philo->data))
		printf("%ld %d is thinking\n", get_current_time_ms()
			- philo->data->start_time, philo->id);
	safe_mutex(&philo->data->print_lock, UNLOCK);
	usleep(1000);
}
