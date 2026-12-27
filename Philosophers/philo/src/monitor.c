/* ************************************************************************** */
/*		                                                                    */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 21:42:17 by skteifan          #+#    #+#             */
/*   Updated: 2025/06/29 21:42:17 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_log_died(t_data *data, int i)
{
	pthread_mutex_lock(&data->print_mutex);
	printf("%li %d died\n", get_current_time(data), i + 1);
	pthread_mutex_unlock(&data->print_mutex);
}

int	check_one_died(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		pthread_mutex_lock(&data->last_meal_mutex);
		if ((get_current_time(data) - data->philos[i]->time_last_meal)
			> data->time_to_die)
		{
			pthread_mutex_unlock(&data->last_meal_mutex);
			return (i);
		}
		pthread_mutex_unlock(&data->last_meal_mutex);
		i++;
	}
	return (-1);
}

int	check_all_full(t_data *data)
{
	int	i;
	int	flag;

	i = 0;
	flag = 0;
	while (i < data->num_of_philos)
	{
		pthread_mutex_lock(&data->last_meal_mutex);
		if (data->philos[i]->times_ate < data->num_philos_must_eat)
		{
			flag = 1;
		}
		pthread_mutex_unlock(&data->last_meal_mutex);
		if (flag == 1)
			return (0);
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	int		died_id;
	t_data	*data;

	data = (t_data *)arg;
	if (data->num_of_philos == 1)
		return (NULL);
	while (1)
	{
		died_id = check_one_died(data);
		if (died_id >= 0)
		{
			set_died_flag(data);
			print_log_died(data, died_id);
			break ;
		}
		if (data->num_philos_must_eat > 0 && check_all_full(data))
		{
			set_died_flag(data);
			break ;
		}
		usleep(1000);
	}
	return (NULL);
}
