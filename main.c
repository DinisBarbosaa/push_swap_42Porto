/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:11:28 by dinis             #+#    #+#             */
/*   Updated: 2026/12/14 02:44:27 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_stack	stack_a;
	t_stack	stack_b;

	if (argc < 2)
		return (0);
	stack_init(&stack_a);
	stack_init(&stack_b);
	parse_args(argc, argv, &stack_a, &stack_b);
	simple_sort(&stack_a, &stack_b);
	free_stack(&stack_a);
	return (0);
}
