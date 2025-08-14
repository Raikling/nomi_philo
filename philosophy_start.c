/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophy_start.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:16:30 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/08/14 16:35:23 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (!sim_finished(philo->data))
	{
		pick_up_forks(philo);
		if (sim_finished(philo->data) || philo->data->philo_nb == 1)
		{
			if (philo->data->philo_nb == 1 && !sim_finished(philo->data))
				ft_usleep(1000, philo->data);
			put_down_forks(philo);
			break ;
		}
		eat(philo);
		put_down_forks(philo);
		if (sim_finished(philo->data))
			break ;
		philo_sleep(philo);
		if (sim_finished(philo->data))
			break ;
		think(philo);
	}
	return (NULL);
}

bool	check_death(t_data *data)
{
	int	i;

	long (now), (timestamp);
	i = 0;
	while (i < data->philo_nb)
	{
		now = get_current_time_ms();
		safe_mutex(&data->philos[i].meal_lock, LOCK);
		if (!data->philos[i].is_full && now - \
			data->philos[i].last_meal_time >= data->time_to_die)
		{
			timestamp = now - data->start_time;
			safe_mutex(&data->print_lock, LOCK);
			printf("%ld %d died\n", timestamp, data->philos[i].id);
			safe_mutex(&data->print_lock, UNLOCK);
			safe_mutex(&data->sim_lock, LOCK);
			data->end_sim = true;
			safe_mutex(&data->sim_lock, UNLOCK);
			safe_mutex(&data->philos[i].meal_lock, UNLOCK);
			return (true);
		}
		safe_mutex(&data->philos[i].meal_lock, UNLOCK);
		i++;
	}
	return (false);
}

bool	check_all_full(t_data *data)
{
	int	i;
	int	all_full;

	all_full = 1;
	i = 0;
	while (i < data->philo_nb)
	{
		safe_mutex(&data->philos[i].meal_lock, LOCK);
		if (!data->philos[i].is_full)
			all_full = 0;
		safe_mutex(&data->philos[i].meal_lock, UNLOCK);
		i++;
	}
	if (all_full)
	{
		safe_mutex(&data->sim_lock, LOCK);
		data->end_sim = true;
		safe_mutex(&data->sim_lock, UNLOCK);
		return (true);
	}
	return (false);
}

void	*monitor(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (!data->end_sim)
	{
		if (check_death(data))
			return (NULL);
		if (check_all_full(data))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}

void	philosophy_start(t_data *data)
{
	int			i;
	pthread_t	monitor_thread;

	i = 0;
	data->start_time = get_current_time_ms();
	while (i < data->philo_nb)
	{
		data->philos[i].last_meal_time = data->start_time;
		i++;
	}
	i = 0;
	while (i < data->philo_nb)
	{
		safe_pthread(&data->philos[i].philo_thread, philo_routine,
			&data->philos[i], CREATE);
		i++;
	}
	safe_pthread(&monitor_thread, monitor, data, CREATE);
	i = 0;
	while (i < data->philo_nb)
	{
		safe_pthread(&data->philos[i].philo_thread, NULL, NULL, JOIN);
		i++;
	}
	safe_pthread(&monitor_thread, NULL, NULL, JOIN);
}
