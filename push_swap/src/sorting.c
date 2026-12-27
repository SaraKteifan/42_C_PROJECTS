/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:24:11 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/24 15:24:12 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_sorted(t_stack **a)
{
	t_stack	*tmp;

	tmp = *a;
	while (tmp->next)
	{
		if (tmp->value > tmp->next->value)
			return (1);
		tmp = tmp->next;
	}
	return (0);
}

void	sort_3(t_stack **a)
{
	if ((*a)->value > (*a)->next->value)
		swap_a(a);
	if ((*a)->next->value > (*a)->next->next->value)
		r_rotate_a(a);
	if ((*a)->value > (*a)->next->value)
		swap_a(a);
}

void	sort_4(t_stack **a, t_stack **b)
{
	int	i;
	int	min;

	min = get_min(a);
	i = min_position(a, min);
	if (i == 1)
		rotate_a(a);
	else if (i == 2)
	{
		r_rotate_a(a);
		r_rotate_a(a);
	}
	else if (i == 3)
		r_rotate_a(a);
	push_b(a, b);
	sort_3(a);
	push_a(b, a);
}

void	sort_5(t_stack **a, t_stack **b)
{
	int	i;
	int	min;

	min = get_min(a);
	i = min_position(a, min);
	if (i == 1)
		rotate_a(a);
	else if (i == 2)
	{
		rotate_a(a);
		rotate_a(a);
	}
	else if (i == 3)
	{
		r_rotate_a(a);
		r_rotate_a(a);
	}
	else if (i == 4)
		r_rotate_a(a);
	push_b(a, b);
	sort_4(a, b);
	push_a(b, a);
}

void	sort_stack(t_stack **a, t_stack **b)
{
	int	count;
	int	d;

	count = count_stack(a);
	if (!check_sorted(a) || count < 2)
		return ;
	if (count == 2)
	{
		if ((*a)->value > (*a)->next->value)
			swap_a(a);
	}
	else if (count == 3)
		sort_3(a);
	else if (count == 4)
		sort_4(a, b);
	else if (count == 5)
		sort_5(a, b);
	else
	{
		indexing(a, count);
		d = get_digits(count);
		radix_sort(a, b, count, d);
	}
}
