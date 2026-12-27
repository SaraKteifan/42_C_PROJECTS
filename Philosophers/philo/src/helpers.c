/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 16:27:27 by skteifan          #+#    #+#             */
/*   Updated: 2025/08/28 09:08:47 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_current_time(t_data *data)
{
	struct timeval	tv;
	long			current_time;

	gettimeofday(&tv, NULL);
	current_time = get_time_in_ms(tv) - data->start_time;
	return (current_time);
}

void	print_log(t_philo *philo, char *action)
{
	long	current_time;

	current_time = get_current_time(philo->data);
	pthread_mutex_lock(&philo->data->print_mutex);
	if (!check_philo_died(philo->data))
		printf("%li %d %s\n", current_time, philo->id + 1, action);
	pthread_mutex_unlock(&philo->data->print_mutex);
}

void	ft_usleep(long time_to_sleep, t_data *data)
{
	long	start_time;

	start_time = get_current_time(data);
	while (1)
	{
		if (check_philo_died(data))
			return ;
		if (get_current_time(data) - start_time >= time_to_sleep)
			return ;
		usleep(100);
	}
}

int	check_philo_died(t_data *data)
{
	pthread_mutex_lock(&data->dead_mutex);
	if (data->end_flag == 1)
	{
		pthread_mutex_unlock(&data->dead_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->dead_mutex);
	return (0);
}

void	set_died_flag(t_data *data)
{
	pthread_mutex_lock(&data->dead_mutex);
	data->end_flag = 1;
	pthread_mutex_unlock(&data->dead_mutex);
}
