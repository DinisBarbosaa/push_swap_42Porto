/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:12:02 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/22 02:34:45 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*adaptive_sort(t_stack *a, t_stack *b, double disorder)
{
	if (disorder < SIMPLE_LIMIT)
	{
		simple_sort(a, b);
		return ("Adaptive / O(n^2)");
	}
	if (disorder < MEDIUM_LIMIT)
	{
		medium_sort(a, b);
		return ("Adaptive / O(n sqrt(n))");
	}
	complex_sort(a, b);
	return ("Adaptive / O(n log n)");
}
