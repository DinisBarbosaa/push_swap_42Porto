/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:12:02 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/18 16:18:15 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_stack *a, t_stack *b)
{
	if (a->size <= 5)
		simple_sort(a, b);
	else if (a->size <= 100)
		medium_sort(a, b);
	else
		complex_sort(a, b);
}