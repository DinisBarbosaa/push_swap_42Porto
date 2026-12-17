/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:12:02 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/17 11:12:08 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_stack *a, t_stack *b)
{
	double	disorder;

	disorder = compute_disorder(a);
	if (disorder < SIMPLE_LIMIT)
		simple_sort(a, b);
	else if (disorder < MEDIUM_LIMIT)
		medium_sort(a, b);
	else
		complex_sort(a, b);
}
