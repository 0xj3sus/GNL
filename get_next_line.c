/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: yhayyani <yhayyani@student.1337.ma>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 18:24:35 by yhayyani         #+#    #+#              */
/*   Updated: 2026/11/28 18:31:48 by yhayyani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*append_stash(char *stash, char *buffer)
{
	char	*tmp;

	tmp = ft_strjoin(stash, buffer);
	free(stash);
	return (tmp);
}

static char	*read_to_stash(int fd, char *stash, size_t size)
{
	char	*buffer;
	ssize_t	ret;

	if (ft_strchr(stash, '\n'))
		return (stash);
	buffer = malloc(size + 1);
	if (!buffer)
		return (gnl_free(stash));
	ret = 1;
	while (ret > 0)
	{
		ret = read(fd, buffer, size);
		if (ret <= 0)
			break ;
		buffer[ret] = '\0';
		stash = append_stash(stash, buffer);
		if (!stash || ft_strchr(buffer, '\n'))
			break ;
	}
	free(buffer);
	if (ret < 0)
		return (gnl_free(stash));
	return (stash);
}

static char	*extract_line(char *stash)
{
	char	*line;
	size_t	i;
	size_t	j;

	if (!stash || !*stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*update_stash(char *stash)
{
	char	*new_stash;
	size_t	i;
	size_t	j;

	if (!stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	if (!stash[i])
		return (gnl_free(stash));
	new_stash = malloc(ft_strlen(stash) - i + 1);
	if (!new_stash)
		return (gnl_free(stash));
	j = 0;
	while (stash[i + j])
	{
		new_stash[j] = stash[i + j];
		j++;
	}
	new_stash[j] = '\0';
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			has_rest;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		stash = gnl_free(stash);
		return (NULL);
	}
	stash = read_to_stash(fd, stash, BUFFER_SIZE);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		stash = gnl_free(stash);
		return (NULL);
	}
	has_rest = (stash[ft_strlen(line)] != '\0');
	stash = update_stash(stash);
	if (has_rest && !stash)
		return (gnl_free(line));
	return (line);
}
