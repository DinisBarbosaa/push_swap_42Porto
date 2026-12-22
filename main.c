/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinbarbo <dinbarbo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:11:28 by dinis             #+#    #+#             */
/*   Updated: 2026/12/22 17:22:15 by dinbarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	solve(t_stack *a, t_stack *b, t_flags *flags)
{
	double		disorder;
	const char	*name;

	disorder = compute_disorder(a);
	name = "Adaptive / O(n^2)";
	if (flags->strategy == SIMPLE)
		name = "Simple / O(n^2)";
	else if (flags->strategy == MEDIUM)
		name = "Medium / O(n sqrt(n))";
	else if (flags->strategy == COMPLEX)
		name = "Complex / O(n log n)";
	else if (disorder >= SIMPLE_LIMIT && disorder < MEDIUM_LIMIT)
		name = "Adaptive / O(n sqrt(n))";
	else if (disorder >= MEDIUM_LIMIT)
		name = "Adaptive / O(n log n)";
	if (!is_sorted(a))
		name = run_sort(a, b, flags, disorder);
	if (flags->bench)
		print_bench(a, b, disorder, name);
}

int	main(int argc, char **argv)
{
	t_stack	stack_a;
	t_stack	stack_b;
	t_flags	flags;
	int		first;

	if (argc < 2)
		return (0);
	stack_init(&stack_a);
	stack_init(&stack_b);
	first = parse_flags(argc, argv, &flags);
	if (first >= argc)
		return (0);
	parse_args(argc - (first - 1), argv + (first - 1), &stack_a, &stack_b);
	solve(&stack_a, &stack_b, &flags);
	free_stack(&stack_a);
	free_stack(&stack_b);
	return (0);
}
