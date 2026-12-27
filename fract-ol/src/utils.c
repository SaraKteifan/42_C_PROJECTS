/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 14:36:10 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/22 16:11:02 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

double	ft_atof(char *s)
{
	long	integer;
	double	fraction;
	double	fract;
	int		sign;

	integer = 0;
	fraction = 0;
	fract = 1;
	sign = 1;
	while (*s == 32 || (*s >= 9 && *s <= 13))
		s++;
	if (*s == '-' || *s == '+')
		if (*s++ == '-')
			sign *= -1;
	while (*s && *s != '.')
		integer = (integer * 10) + (*s++ - 48);
	if (*s == '.')
		s++;
	while (*s)
	{
		fract /= 10;
		fraction = fraction + (*s++ - 48) * fract;
	}
	return ((integer + fraction) * sign);
}

double	scaling(double n, double new_min, double new_max, double old_max)
{
	return ((new_max - new_min) * n / (old_max) + new_min);
}

t_complex	complex_square(t_complex z)
{
	t_complex	res;

	res.x = (z.x * z.x) - (z.y * z.y);
	res.y = 2 * z.x * z.y;
	return (res);
}

t_complex	complex_sum(t_complex z1, t_complex z2)
{
	t_complex	res;

	res.x = z1.x + z2.x;
	res.y = z1.y + z2.y;
	return (res);
}
