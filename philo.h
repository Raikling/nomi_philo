/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aben-hzz <aben-hzz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:16:20 by aben-hzz          #+#    #+#             */
/*   Updated: 2025/07/29 12:09:04 by aben-hzz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <errno.h>
# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_data	t_data;

typedef struct s_fork
{
	pthread_mutex_t		fork;
	int					fork_id;
}						t_fork;

typedef struct s_philo
{
	pthread_t			philo_thread;
	int					id;
	long				meal_eaten;
	long				last_meal_time;
	t_fork				*left_fork;
	t_fork				*right_fork;
	bool				is_full;
	pthread_mutex_t		meal_lock;
	t_data				*data;

}						t_philo;

struct					s_data
{
	long				philo_nb;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	long				meal_required;
	long				start_time;
	bool				end_sim;
	pthread_mutex_t		print_lock;
	pthread_mutex_t		sim_lock;
	t_philo				*philos;
	t_fork				*forks;
};

typedef enum e_thread_code
{
	CREATE,
	JOIN,
	DETACH,
}						t_thread_code;

typedef enum e_mutex_code
{
	INIT,
	LOCK,
	UNLOCK,
	DESTROY,
}						t_mutex_code;

void					error_exit(char *error);
void					parsing(t_data *data, char **av);
void					*safe_malloc(size_t size);
void					safe_mutex(pthread_mutex_t *mutex, t_mutex_code code);
void					safe_pthread(pthread_t *thread, void *(*fo)(void *),
							void *data, t_thread_code code);
void					init_data(t_data *data);
bool					sim_finished(t_data *data);
long					get_current_time_ms(void);
void					pick_up_forks(t_philo *philo);
void					put_down_forks(t_philo *philo);
void					eat(t_philo *philo);
void					philo_sleep(t_philo *philo);
void					think(t_philo *philo);
void					philosophy_start(t_data *data);
void					cleanup(t_data *data);
void					pick_up_right_fork_first(t_philo *philo);
void					pick_up_left_fork_first(t_philo *philo);
void					ft_usleep(long time, t_data *data);

#endif
