/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:15:04 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/07/29 12:24:53 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_nb)
	{
		safe_mutex(&data->philos[i].meal_lock, DESTROY);
		safe_mutex(&data->forks[i].fork, DESTROY);
		i++;
	}
	safe_mutex(&data->print_lock, DESTROY);
	safe_mutex(&data->sim_lock, DESTROY);
	free(data->forks);
	free(data->philos);
}

void	ft_usleep(long time, t_data *data)
{
	long	start;

	start = get_current_time_ms();
	while (!sim_finished(data) && (get_current_time_ms() - start) < time)
	{
		if (sim_finished(data))
			break ;
		usleep(50);
	}
}
