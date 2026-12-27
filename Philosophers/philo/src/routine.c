/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:44:46 by skteifan          #+#    #+#             */
/*   Updated: 2025/08/28 09:48:34 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	take_forks(t_philo *philo)
{
	if (check_philo_died(philo->data))
		return (1);
	pthread_mutex_lock(&philo->data->forks[philo->forks[0]]);
	print_log(philo, "has taken a fork");
	if (check_philo_died(philo->data))
	{
		pthread_mutex_unlock(&philo->data->forks[philo->forks[0]]);
		return (1);
	}
	pthread_mutex_lock(&philo->data->forks[philo->forks[1]]);
	print_log(philo, "has taken a fork");
	if (check_philo_died(philo->data))
	{
		pthread_mutex_unlock(&philo->data->forks[philo->forks[0]]);
		pthread_mutex_unlock(&philo->data->forks[philo->forks[1]]);
		return (1);
	}
	return (0);
}

void	philo_eat(t_philo *philo)
{
	long	current_time;

	if (take_forks(philo) == 1)
		return ;
	pthread_mutex_lock(&philo->data->last_meal_mutex);
	current_time = get_current_time(philo->data);
	philo->time_last_meal = current_time;
	if (philo->data->num_philos_must_eat > 0)
		philo->times_ate += 1;
	pthread_mutex_unlock(&philo->data->last_meal_mutex);
	print_log(philo, "is eating");
	ft_usleep(philo->data->time_to_eat, philo->data);
	pthread_mutex_unlock(&philo->data->forks[philo->forks[0]]);
	pthread_mutex_unlock(&philo->data->forks[philo->forks[1]]);
}

void	philo_think(t_philo *philo)
{
	print_log(philo, "is thinking");
	if (philo->data->num_of_philos % 2 == 1)
		ft_usleep(1, philo->data);
}

void	philo_sleep(t_philo *philo)
{
	print_log(philo, "is sleeping");
	ft_usleep(philo->data->time_to_sleep, philo->data);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_of_philos == 1)
	{
		print_log(philo, "has taken a fork");
		ft_usleep(philo->data->time_to_die, philo->data);
		print_log(philo, "died");
		return (NULL);
	}
	if (philo->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		if (check_philo_died(philo->data))
			break ;
		philo_eat(philo);
		if (check_philo_died(philo->data))
			break ;
		philo_sleep(philo);
		if (check_philo_died(philo->data))
			break ;
		philo_think(philo);
	}
	return (NULL);
}
