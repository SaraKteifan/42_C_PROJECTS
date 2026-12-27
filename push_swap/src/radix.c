/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:24:02 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/24 15:24:03 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	indexing(t_stack **a, int count)
{
	int		i;
	int		min;
	t_stack	*tmp;

	i = 0;
	min = get_min(a);
	tmp = *a;
	while (i < count)
	{
		if (i > 0)
		{
			min = get_next_min(a, min);
			tmp = *a;
		}
		while (tmp)
		{
			if (tmp->value == min)
			{
				tmp->index = i;
				break ;
			}
			tmp = tmp->next;
		}
		i++;
	}
}

int	get_digits(int count)
{
	int	d;
	int	res;

	d = 0;
	res = count;
	while (res)
	{
		res /= 2;
		d++;
	}
	return (d);
}

void	radix_sort(t_stack **a, t_stack **b, int count, int d)
{
	int	i;
	int	j;

	i = 0;
	while (i < d)
	{
		j = 0;
		while (j++ < count)
		{
			if ((*a)->index & (1 << i))
				rotate_a(a);
			else
				push_b(a, b);
		}
		while (*b)
			push_a(b, a);
		i++;
	}
}
