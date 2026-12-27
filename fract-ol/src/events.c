/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 16:20:30 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/23 10:20:19 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	close_handle(t_fractal *fractal)
{
	mlx_destroy_image(fractal->mlx_ptr, fractal->img.img);
	mlx_destroy_window(fractal->mlx_ptr, fractal->win_ptr);
	mlx_destroy_display(fractal->mlx_ptr);
	free(fractal->mlx_ptr);
	exit(0);
}

int	key_handle(int keycode, t_fractal *fractal)
{
	if (keycode == XK_Escape)
		close_handle(fractal);
	return (0);
}

int	zoom_handle(int button, int x, int y, t_fractal *fractal)
{
	(void)x;
	(void)y;
	if (button == Button4)
	{
		fractal->zoom *= 1.01;
		if (fractal->zoom >= 1.0)
			fractal->iter += 1;
	}
	else if (button == Button5)
	{
		fractal->zoom *= 0.99;
		if (fractal->zoom >= 1.0)
			fractal->iter -= 1;
	}
	render_fractal(fractal);
	return (0);
}

void	handle_events(t_fractal *fractal)
{
	mlx_hook(fractal->win_ptr, ButtonPress, ButtonPressMask,
		zoom_handle, fractal);
	mlx_hook(fractal->win_ptr, KeyPress, KeyPressMask, key_handle, fractal);
	mlx_hook(fractal->win_ptr, DestroyNotify, StructureNotifyMask,
		close_handle, fractal);
}
