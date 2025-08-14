/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:16:09 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/07/28 15:21:28 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	assign_fork(t_philo *philo, t_fork *forks, int pos)
{
	int	philo_nb;

	philo_nb = philo->data->philo_nb;
	philo->left_fork = &forks[pos];
	philo->right_fork = &forks[(pos + 1) % philo_nb];
}

void	init_philo(t_data *data)
{
	int		i;
	t_philo	*philo;

	i = 0;
	while (i < data->philo_nb)
	{
		philo = &data->philos[i];
		philo->id = i + 1;
		philo->is_full = false;
		philo->data = data;
		philo->meal_eaten = 0;
		philo->last_meal_time = data->start_time;
		safe_mutex(&philo->meal_lock, INIT);
		assign_fork(philo, data->forks, i);
		i++;
	}
}

void	init_data(t_data *data)
{
	int	i;

	i = 0;
	data->start_time = 0;
	data->end_sim = false;
	safe_mutex(&data->print_lock, INIT);
	safe_mutex(&data->sim_lock, INIT);
	data->philos = safe_malloc(sizeof(t_philo) * data->philo_nb);
	data->forks = safe_malloc(sizeof(t_fork) * data->philo_nb);
	while (i < data->philo_nb)
	{
		safe_mutex(&data->forks[i].fork, INIT);
		data->forks[i].fork_id = i;
		i++;
	}
	init_philo(data);
}
