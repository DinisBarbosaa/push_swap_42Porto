/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:16:02 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/14 02:45:36 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	push(t_stack *src, t_stack *dest)
{
	t_node	*temp;

	if (!src || !src->top)
		return ;
	temp = src->top;
	src->top = src->top->next;
	if (src->top)
		src->top->prev = NULL;
	else
		src->bottom = NULL;
	temp->next = dest->top;
	if (dest->top)
		dest->top->prev = temp;
	else
		dest->bottom = temp;
	dest->top = temp;
	dest->top->prev = NULL;
	src->size--;
	dest->size++;
}
