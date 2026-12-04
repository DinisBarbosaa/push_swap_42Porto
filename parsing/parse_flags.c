/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:02:10 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/03 22:42:49 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	parse_flags(int argc, char **argv, t_flags *flags)
{
	int	i;
	
	i = 1;
	if (!flags || !argv)
		return (i);
	while (i < argc && argv[i][0] == '-')
	{
		if (ft_strcmp(argv[i], "-v") == 0)
			flags->verbose = 1;
		else if (ft_strcmp(argv[i], "-c") == 0)
			flags->color = 1;
		else
			break ;
		i++;
	}
}
