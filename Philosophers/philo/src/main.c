/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:11:35 by skteifan          #+#    #+#             */
/*   Updated: 2025/08/27 16:34:50 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	run_sim(t_data *data)
{
	struct timeval	start_time;
	pthread_t		monitor;

	gettimeofday(&start_time, NULL);
	data->start_time = get_time_in_ms(start_time);
	if (initiate_philos(data) == 1)
		return (1);
	if (create_philo_threads(data) == 1)
		return (1);
	if (pthread_create(&monitor, NULL, &monitor_routine, data) != 0)
	{
		set_died_flag(data);
		join_philos(data, data->num_of_philos);
		destroy_all_mutexes(data);
		cleanup_philos(data, data->num_of_philos);
		free(data->forks);
		return (1);
	}
	pthread_join(monitor, NULL);
	join_philos(data, data->num_of_philos);
	destroy_all_mutexes(data);
	return (0);
}

int	main(int argc, char **argv)
{
	int		ret;
	t_data	data;

	if (argc == 5 || argc == 6)
	{
		if (validate_args(argc, argv) == 1)
			return (1);
		ret = initiate_data(argc, argv, &data);
		if (ret == 1)
			return (1);
		else if (ret == 2)
			return (0);
		if (run_sim(&data) == 1)
			return (1);
	}
	else
	{
		write(2, "Incorrect number of arguments!\n", 31);
		return (1);
	}
	cleanup_philos(&data, data.num_of_philos);
	free(data.forks);
	return (0);
}
