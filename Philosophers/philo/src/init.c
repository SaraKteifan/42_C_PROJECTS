/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 10:04:13 by skteifan          #+#    #+#             */
/*   Updated: 2025/08/28 08:59:33 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	initiate_forks(t_data *data)
{
	int	i;

	i = 0;
	data->forks = malloc(data->num_of_philos * sizeof(pthread_mutex_t));
	if (!data->forks)
		return (1);
	while (i < data->num_of_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			destroy_forks_mutex(data, i);
			return (1);
		}
		i++;
	}
	return (0);
}

int	initiate_mutexes(t_data *data)
{
	if (pthread_mutex_init(&data->dead_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->dead_mutex);
		return (1);
	}
	if (pthread_mutex_init(&data->last_meal_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->dead_mutex);
		pthread_mutex_destroy(&data->print_mutex);
		return (1);
	}
	if (initiate_forks(data) != 0)
	{
		pthread_mutex_destroy(&data->dead_mutex);
		pthread_mutex_destroy(&data->print_mutex);
		pthread_mutex_destroy(&data->last_meal_mutex);
		if (data->forks)
			free(data->forks);
		return (1);
	}
	return (0);
}

int	initiate_data(int argc, char **argv, t_data *data)
{
	data->num_of_philos = (int)ft_atol(argv[1]);
	data->time_to_die = ft_atol(argv[2]);
	data->time_to_eat = ft_atol(argv[3]);
	data->time_to_sleep = ft_atol(argv[4]);
	if (argc == 6)
		data->num_philos_must_eat = ft_atol(argv[5]);
	else
		data->num_philos_must_eat = -1;
	if (data->num_of_philos == 0)
	{
		write(2, "Invalid number of philosophers!\n", 32);
		return (1);
	}
	if (data->num_philos_must_eat == 0)
	{
		write(1, "Philosophers have nothing to do!\n", 33);
		return (2);
	}
	if (initiate_mutexes(data) != 0)
		return (1);
	pthread_mutex_lock(&data->dead_mutex);
	data->end_flag = 0;
	pthread_mutex_unlock(&data->dead_mutex);
	return (0);
}
