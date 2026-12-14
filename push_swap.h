/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 02:33:43 by sotto             #+#    #+#             */
/*   Updated: 2026/12/14 02:37:24 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>
# include <unistd.h>

# define MAX_INT 2147483647
# define MIN_INT -2147483648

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

void	swap(t_stack *stack);
void	push(t_stack *from, t_stack *to);
void	rotate(t_stack *stack);
void	reverse_rotate(t_stack *stack);

int		ft_isdigit(char c);
size_t	ft_strlen(const char *s);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strdup(const char *s);
char	*ft_substr(const char *s, unsigned int start, size_t len);
long	ft_atol(const char *s);
char	**ft_split(char const *s, char c);
void	free_split(char **split);
int		parse_flags(int argc, char **argv, t_flags *flags);
void	parse_args(int argc, char **argv, t_stack *stack, t_stack *stack_b);
void	error_exit(t_stack *stack_a, t_stack *stack_b);

void	stack_init(t_stack *stack);
t_node	*new_node(int value);
void	add_back(t_stack *stack, t_node *node);
void	free_stack(t_stack *stack);
int		has_duplicate(t_stack *stack, int value);
int		is_sorted(t_stack *stack);

void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);

void	simple_sort(t_stack *a, t_stack *b);

#endif