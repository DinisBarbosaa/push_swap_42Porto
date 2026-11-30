/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parc_args.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vicarauj <vicarauj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:05:44 by vicarauj          #+#    #+#             */
/*   Updated: 2026/11/30 15:52:43 by vicarauj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	parse_args(int argc, char **argv, t_stack *stack, t_stack *stack_b)
{
	int	i;
	int	j;
	char	**args;

	if(!stack || !stack_b)
		return (1);
	i = 0;
	while (i < argc)
	{
		args = ft_split(argv[i], ' ');
		if(!args)
			return (error_exit(stack, stack_b));
		j = 0;
		while (args[j])
		{
			if(process_arg(stack, stack_b, args[j]))
			{
				return (1);
			}
			j++;
		}
		free_split(args);
		i++;
	}
	return (0);
}
