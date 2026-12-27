/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:00:07 by skteifan          #+#    #+#             */
/*   Updated: 2025/06/23 14:00:07 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <unistd.h>
# include <sys/time.h>
# include <string.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>

/******************************************************************************
*                                   Structs                                   *
******************************************************************************/

typedef struct s_philo	t_philo;

typedef struct s_data
{
	long				start_time;
	int					end_flag;
	int					num_of_philos;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	long				num_philos_must_eat;
	pthread_mutex_t		dead_mutex;
	pthread_mutex_t		print_mutex;
	pthread_mutex_t		last_meal_mutex;
	pthread_mutex_t		*forks;
	t_philo				**philos;
}	t_data;

typedef struct s_philo
{
	pthread_t	th;
	int			id;
	long		time_last_meal;
	long		times_ate;
	int			forks[2];
	t_data		*data;
}	t_philo;

/******************************************************************************
*                             Function Prototypes                             *
******************************************************************************/

int		ft_strlen(char *s);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
long	ft_atol(const char *nptr);
long	get_time_in_ms(struct timeval time_val);

int		validate_args(int argc, char **argv);
int		initiate_data(int argc, char **argv, t_data *data);
int		initiate_philos(t_data *data);
int		create_philo_threads(t_data *data);
void	*routine(void *arg);
void	*monitor_routine(void *arg);
long	get_current_time(t_data *data);
void	print_log(t_philo *philo, char *action);
void	ft_usleep(long time_to_sleep, t_data *data);
int		check_philo_died(t_data *data);
void	set_died_flag(t_data *data);

void	cleanup_philos(t_data *data, int end);
void	join_philos(t_data *data, int end);
void	destroy_forks_mutex(t_data *data, int end);
void	destroy_all_mutexes(t_data *data);

#endif
