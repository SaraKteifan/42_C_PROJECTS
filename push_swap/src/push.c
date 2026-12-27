/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 16:00:35 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/21 16:00:37 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(t_stack **from, t_stack **to)
{
	t_stack	*tmp;

	if (!(*from))
		return ;
	tmp = (*from);
	(*from) = (*from)->next;
	tmp->next = (*to);
	(*to) = tmp;
}

void	push_a(t_stack **from, t_stack **to)
{
	push(from, to);
	write(1, "pa\n", 3);
}

void	push_b(t_stack **from, t_stack **to)
{
	push(from, to);
	write(1, "pb\n", 3);
}
