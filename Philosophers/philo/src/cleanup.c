/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 19:01:41 by skteifan          #+#    #+#             */
/*   Updated: 2025/08/22 19:01:41 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup_philos(t_data *data, int end)
{
	int	i;

	i = 0;
	while (i < end)
	{
		free(data->philos[i]);
		i++;
	}
	free(data->philos);
}

void	join_philos(t_data *data, int end)
{
	int	i;

	i = 0;
	while (i < end)
	{
		pthread_join(data->philos[i]->th, NULL);
		i++;
	}
}

void	destroy_forks_mutex(t_data *data, int end)
{
	int	i;

	i = 0;
	while (i < end)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
}

void	destroy_all_mutexes(t_data *data)
{
	pthread_mutex_destroy(&data->dead_mutex);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->last_meal_mutex);
	destroy_forks_mutex(data, data->num_of_philos);
}
