/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 13:31:06 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/23 11:29:20 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	wrong_args(void)
{
	ft_putstr_fd(ERROR_MSG, 1);
	exit(1);
}

static int	is_double(char *s)
{
	int	i;
	int	dot;
	int	digits;

	i = 0;
	dot = 0;
	digits = 0;
	if (!s || !*s)
		return (0);
	if (s[i] == '+' || s[i] == '-')
		i++;
	while (s[i])
	{
		if (ft_isdigit(s[i]))
			digits++;
		else if (s[i] == '.')
		{
			if (dot++)
				return (0);
		}
		else
			return (0);
		i++;
	}
	return (digits);
}

static int	handle_julia_args(int argc, char **argv, t_fractal *fractal)
{
	if (argc == 2)
	{
		fractal->julia_x = -0.8;
		fractal->julia_y = 0.156;
	}
	else if (argc == 4)
	{
		if (!is_double(argv[2]) || !is_double(argv[3]))
			return (0);
		fractal->julia_x = ft_atof(argv[2]);
		fractal->julia_y = ft_atof(argv[3]);
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_fractal	fractal;

	if (argc == 2 && !ft_strncmp(argv[1], "mandelbrot", 11))
	{
		fractal.name = argv[1];
		initialize_fractal(&fractal);
		render_fractal(&fractal);
		mlx_loop(fractal.mlx_ptr);
	}
	else if ((argc == 2 || argc == 4) && !ft_strncmp(argv[1], "julia", 6))
	{
		fractal.name = argv[1];
		if (!handle_julia_args(argc, argv, &fractal))
			wrong_args();
		initialize_fractal(&fractal);
		render_fractal(&fractal);
		mlx_loop(fractal.mlx_ptr);
	}
	else
		wrong_args();
}
