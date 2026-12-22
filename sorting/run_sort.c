/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:34:51 by dinbarbo          #+#    #+#             */
/*   Updated: 2026/12/22 02:35:36 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*run_sort(t_stack *a, t_stack *b, t_flags *f, double disorder)
{
	if (f->strategy == SIMPLE)
	{
		simple_sort(a, b);
		return ("Simple / O(n^2)");
	}
	if (f->strategy == MEDIUM)
	{
		medium_sort(a, b);
		return ("Medium / O(n sqrt(n))");
	}
	if (f->strategy == COMPLEX)
	{
		complex_sort(a, b);
		return ("Complex / O(n log n)");
	}
	return (adaptive_sort(a, b, disorder));
}
