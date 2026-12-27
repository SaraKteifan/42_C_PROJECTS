/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:44:19 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/23 10:25:25 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "mlx.h"
# include "../lib/libft/libft.h"

# define MALLOC_ERROR "malloc failed!"
# define ERROR_MSG	"Please type one of the following options:\n\
	\"./fractol mandelbrot\"\nor\n\
	\"./fractol julia\"\nor\n\
	\"./fractol julia <value1> <value2>\"\n"

# define WIDTH 700
# define HEIGHT 700
# define SCALE_MIN -2
# define SCALE_MAX 2
# define BLACK       0x000000
# define WHITE       0xFFFFFF

typedef struct s_complex
{
	double	x;
	double	y;
}	t_complex;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}				t_img;

typedef struct s_fractal
{
	char	*name;
	void	*mlx_ptr;
	void	*win_ptr;
	t_img	img;
	int		iter;
	double	julia_x;
	double	julia_y;
	double	zoom;
}	t_fractal;

void		initialize_fractal(t_fractal *fractal);
void		render_fractal(t_fractal *fractal);
void		handle_julia_pixel(int x, int y, t_fractal *fractal);
void		handle_mandelbrot_pixel(int x, int y, t_fractal *fractal);
void		put_pixel(int x, int y, int color, t_img *img);

void		handle_events(t_fractal *fractal);

double		ft_atof(char *s);
double		scaling(double n, double new_min, double new_max, double old_max);
t_complex	complex_square(t_complex z);
t_complex	complex_sum(t_complex z1, t_complex z2);

#endif
