/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <skteifan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:16:12 by skteifan          #+#    #+#             */
/*   Updated: 2025/06/29 21:13:17 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_exceed_max(char *s, char c)
{
	if (*s == '+')
		s++;
	if (c == 'i')
	{
		if (ft_strlen(s) > 10
			|| (ft_strlen(s) == 10 && ft_strncmp(s, "2147483647", 10) > 0))
		{
			write(2, "Invalid input!\n", 15);
			return (1);
		}
	}
	else if (c == 'l')
	{
		if (ft_strlen(s) > 19 || (ft_strlen(s) == 19
				&& ft_strncmp(s, "9223372036854775807", 19) > 0))
		{
			write(2, "Invalid input!\n", 15);
			return (1);
		}
	}
	return (0);
}

int	is_positive_num(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '+')
		i++;
	while (s[i])
	{
		if (!(s[i] >= '0' && s[i] <= '9'))
		{
			write(2, "Invalid input!\n", 15);
			return (0);
		}
		i++;
	}
	return (1);
}

int	validate_args(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!is_positive_num(argv[i]))
			return (1);
		i++;
	}
	if (is_exceed_max(argv[1], 'i'))
		return (1);
	i = 2;
	while (i < argc)
	{
		if (is_exceed_max(argv[i], 'l'))
			return (1);
		i++;
	}
	return (0);
}
