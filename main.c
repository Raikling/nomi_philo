/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:15:33 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/07/28 15:51:37 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data	data;

	if (ac == 5 || ac == 6)
	{
		parsing(&data, av);
		init_data(&data);
		philosophy_start(&data);
		cleanup(&data);
	}
	else
		error_exit("Wrong number of arguments.\n" \
					"Usage: ./philo <number_of_philosophers> <time_to_die> " \
					"<time_to_eat> <time_to_sleep> [<meals_required>]");
	return (0);
}
//even: timne_to_die = time_to_eat + time_to_sleep + 10
//odd: time_to_die = time_to_eat * 2 + time_to_sleep + 10
