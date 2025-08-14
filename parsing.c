/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:15:41 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/08/02 14:46:23 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	is_space(char c)
{
	return (c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r'
		|| c == ' ');
}

static bool	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static char	*validate_arg(char *str)
{
	int		len;
	char	*arg;

	len = 0;
	while (is_space(*str))
		str++;
	if (*str == '+')
		str++;
	if (*str == '-')
		error_exit("Invalid argument: Negative numbers are not allowed.\n");
	if (!is_digit(*str))
		error_exit("Invalid argument: Only numbers are allowed.\n");
	arg = str;
	while (is_digit(*str))
	{
		len++;
		str++;
	}
	while (is_space(*str))
		str++;
	if (*str != '\0')
		error_exit("Invalid argument: Only numbers are allowed.\n");
	if (len > 10)
		error_exit("Invalid argument: Number too long.\n");
	return (arg);
}

static long	ft_atol(char *arg)
{
	long	nb;

	nb = 0;
	arg = validate_arg(arg);
	while (is_digit(*arg))
	{
		nb = nb * 10 + (*arg - '0');
		arg++;
	}
	if (nb > INT_MAX)
		error_exit("Invalid argument: Number too long, \
				INT_MAX is the LIMIT.\n");
	return (nb);
}

void	parsing(t_data *data, char **av)
{
	data->philo_nb = ft_atol(av[1]);
	data->time_to_die = ft_atol(av[2]);
	data->time_to_eat = ft_atol(av[3]);
	data->time_to_sleep = ft_atol(av[4]);
	if (av[5])
		data->meal_required = ft_atol(av[5]);
	else
		data->meal_required = -1;
}
