/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:05:44 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/14 02:37:22 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	is_number(const char *s)
{
	int	i;

	i = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	if (!ft_isdigit(s[i]))
		return (0);
	while (ft_isdigit(s[i]))
		i++;
	return (s[i] == '\0');
}

static int	process_arg(t_stack *stack, char *arg)
{
	long	n;
	t_node	*node;

	if (!is_number(arg))
		return (1);
	n = ft_atol(arg);
	if (n > MAX_INT || n < MIN_INT)
		return (1);
	if (has_duplicate(stack, (int)n))
		return (1);
	node = new_node((int)n);
	if (!node)
		return (1);
	add_back(stack, node);
	return (0);
}

static void	add_words(t_stack *stack, t_stack *stack_b, char **args)
{
	int	j;

	j = 0;
	while (args[j])
	{
		if (process_arg(stack, args[j]))
		{
			free_split(args);
			error_exit(stack, stack_b);
		}
		j++;
	}
}

void	parse_args(int argc, char **argv, t_stack *stack, t_stack *stack_b)
{
	int		i;
	char	**args;

	if (!stack || !stack_b)
		error_exit(stack, stack_b);
	i = 1;
	while (i < argc)
	{
		args = ft_split(argv[i], ' ');
		if (!args)
			error_exit(stack, stack_b);
		add_words(stack, stack_b, args);
		free_split(args);
		i++;
	}
}
