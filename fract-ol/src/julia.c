/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   julia.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 15:03:06 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/23 10:02:31 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	handle_julia_pixel(int x, int y, t_fractal *fractal)
{
	int			i;
	int			color;
	t_complex	c;
	t_complex	z;

	i = 0;
	c.x = fractal->julia_x;
	c.y = fractal->julia_y;
	z.x = scaling(x, SCALE_MIN, SCALE_MAX, WIDTH) / fractal->zoom;
	z.y = scaling(y, SCALE_MAX, SCALE_MIN, HEIGHT) / fractal->zoom;
	while (i < fractal->iter)
	{
		z = complex_sum(complex_square(z), c);
		if ((z.x * z.x) + (z.y * z.y) > 4)
		{
			color = scaling(i, BLACK, WHITE, fractal->iter);
			put_pixel(x, y, color, &fractal->img);
			return ;
		}
		i++;
	}
	put_pixel(x, y, BLACK, &fractal->img);
}
