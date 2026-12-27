/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 16:26:59 by skteifan          #+#    #+#             */
/*   Updated: 2025/08/27 16:39:19 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	fill_philo_data(t_data *data, t_philo *philo, int i)
{
	philo->id = i;
	philo->time_last_meal = data->start_time;
	philo->times_ate = 0;
	if (philo->id == (data->num_of_philos - 1))
	{
		philo->forks[0] = (i + 1) % data->num_of_philos;
		philo->forks[1] = i;
	}
	else
	{
		philo->forks[0] = i;
		philo->forks[1] = (i + 1) % data->num_of_philos;
	}
	philo->data = data;
}

int	initiate_philos(t_data *data)
{
	int	i;

	i = 0;
	data->philos = malloc(data->num_of_philos * sizeof(t_philo *));
	if (!data->philos)
	{
		destroy_all_mutexes(data);
		free(data->forks);
		return (1);
	}
	while (i < data->num_of_philos)
	{
		data->philos[i] = malloc(sizeof(t_philo));
		if (!data->philos[i])
		{
			destroy_all_mutexes(data);
			free(data->forks);
			cleanup_philos(data, i);
			return (1);
		}
		fill_philo_data(data, data->philos[i], i);
		i++;
	}
	return (0);
}

int	create_philo_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		if (pthread_create(&data->philos[i]->th, NULL,
				&routine, data->philos[i]) != 0)
		{
			set_died_flag(data);
			join_philos(data, i);
			destroy_all_mutexes(data);
			free(data->forks);
			cleanup_philos(data, data->num_of_philos);
			return (1);
		}
		i++;
	}
	return (0);
}
