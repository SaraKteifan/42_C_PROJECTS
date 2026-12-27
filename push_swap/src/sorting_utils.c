/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:24:27 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/24 15:24:28 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_min(t_stack **a)
{
	int		min;
	t_stack	*tmp;

	tmp = *a;
	min = tmp->value;
	while (tmp)
	{
		if (tmp->value < min)
			min = tmp->value;
		tmp = tmp->next;
	}
	return (min);
}

int	get_next_min(t_stack **a, int p_min)
{
	int		min;
	t_stack	*tmp;

	min = INT_MAX;
	tmp = *a;
	while (tmp)
	{
		if ((tmp->value < min) && (tmp->value > p_min))
			min = tmp->value;
		tmp = tmp->next;
	}
	return (min);
}

int	min_position(t_stack **a, int min)
{
	int		i;
	t_stack	*tmp;

	i = 0;
	tmp = *a;
	while (tmp)
	{
		if (min == tmp->value)
			break ;
		i++;
		tmp = tmp->next;
	}
	return (i);
}
