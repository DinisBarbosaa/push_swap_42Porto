/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:07:41 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/01 22:20:28 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H

#define PUSH_SWAP_H
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <unistd.h>

typedef struct s_flags
{
	int	verbose;
	int	color;
}	t_flags;

typedef struct s_moves
{
	int	ra;
	int	rb;
	int	rra;
	int	rrb;
}	t_moves;

typedef struct s_node
{
	int				value;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
	t_moves	*moves;
}	t_stack;

##OPERATIONS
void	swap(t_stack *stack);
void	push(t_stack *from, t_stack *to);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);

##PARSING
int		isdigit(char c);
size_t	ft_strlen(const char *s);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strdup(const char *s);
char	*ft_substr(const char *s, unsigned int start, size_t len);
void	parse_flags(int argc, char **argv, t_flags *flags);
void	parse_args(int argc, char **argv, t_stack *stack, t_stack *stack_b);

#define MAX_INT 2147483647
#define MIN_INT -2147483648
#endif