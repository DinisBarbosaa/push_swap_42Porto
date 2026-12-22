/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dinis <dinis@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 09:59:20 by vicarauj          #+#    #+#             */
/*   Updated: 2026/12/03 14:14:25 by dinis            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static size_t	ft_countwords(char const *s, char c)
{
	size_t	count;
	size_t	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i] && s[i] != c)
		{
			count++;
			while (s[i] && s[i] != c)
				i++;
		}
	}
	return (count);
}

static char	*ft_wordlen(char const *s, char c)
{
	size_t	len;
	size_t	i;
	char	*result;

	len = 0;
	while (s[len] && s[len] != c)
		len++;
	result = malloc(sizeof(char) * (len + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (i < len)
	{
		result[i] = s[i];
		i++;
	}
	result[i] = '\0';
	return (result);
}

static char	**ft_alloc(char const *s, char c)
{
	if (!s)
		return (NULL);
	return ((char **)malloc((ft_countwords(s, c) + 1) * sizeof(char *)));
}

void	free_split(char **split)
{
	size_t	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	size_t	i;
	size_t	j;

	result = ft_alloc(s, c);
	i = 0;
	j = 0;
	while (result && s[i])
	{
		while (s[i] == c)
			i++;
		if (!s[i])
			break ;
		result[j] = ft_wordlen(&s[i], c);
		if (!result[j])
		{
			free_split(result);
			return (NULL);
		}
		i = i + ft_strlen(result[j++]);
	}
	if (result)
		result[j] = NULL;
	return (result);
}
