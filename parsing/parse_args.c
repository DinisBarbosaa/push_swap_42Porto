/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:05:44 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/03 13:56:26 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../push_swap.h"

void	parse_args(int argc, char **argv, t_stack *stack, t_stack *stack_b)
{
	int		i;
	int		j;
	char	**args;

	if (!stack || !stack_b)
		error_exit(stack, stack_b);
	i = 1;
	while (i < argc)
	{
		args = ft_split(argv[i], ' ');
		if (!args)
			error_exit(stack, stack_b);
		j = 0;
		while (args[j])
		{
			if (process_arg(stack, stack_b, args[j]))
			{
				free_split(args);
				error_exit(stack, stack_b);
			}
			j++;
		}
		free_split(args);
		i++;
	}
}

