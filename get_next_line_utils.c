/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line_utils.c                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yhayyani <yhayyani@student.1337.ma>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 18:24:54 by yhayyani         #+#    #+#              */
/*   Updated: 2026/11/28 18:24:55 by yhayyani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *str, int c)
{
	if (!str)
		return (NULL);
	while (*str)
	{
		if (*str == (char) c)
			return ((char *) str);
		str++;
	}
	if ((char) c == '\0')
		return ((char *) str);
	return (NULL);
}

static char	*copy_string(char *word, const char *str)
{
	while (str && *str)
	{
		*word = *str;
		word++;
		str++;
	}
	return (word);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*word;
	char	*copy;
	size_t	fslen;
	size_t	sslen;

	fslen = ft_strlen(s1);
	sslen = ft_strlen(s2);
	if (fslen > (size_t) - 1 - sslen - 1)
		return (NULL);
	word = malloc(fslen + sslen + 1);
	if (!word)
		return (NULL);
	copy = word;
	word = copy_string(word, s1);
	word = copy_string(word, s2);
	*word = '\0';
	return (copy);
}

char	*gnl_free(char *ptr)
{
	free(ptr);
	return (NULL);
}
