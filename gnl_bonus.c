/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 08:57:15 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/20 18:31:49 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gnl_bonus.h"

static char	*free_and_null(char *a, char *b)
{
	free(a);
	free(b);
	return (NULL);
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buff;
	char	*check;
	ssize_t	bytes;

	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!buff)
		return (free_and_null(stash, NULL));
	bytes = 1;
	while (!ft_strchr(stash, '\n') && bytes > 0)
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes < 0)
			return (free_and_null(stash, buff));
		if (bytes == 0)
			break ;
		buff[bytes] = '\0';
		check = ft_strjoin(stash, buff);
		if (!check)
			return (free_and_null(stash, buff));
		stash = check;
	}
	free(buff);
	return (stash);
}

static char	*extract_line(const char *stash)
{
	char	*line;
	size_t	len;
	size_t	i;

	if (!stash)
		return (NULL);
	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (len > 0)
	{
		line[i] = stash[i];
		i++;
		len--;
	}
	line[i] = '\0';
	return (line);
}

static char	*trim_stash(char *stash)
{
	char	*rest;
	size_t	i;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n' && stash[i + 1] != '\0')
		i++;
	else
		return (free_and_null(stash, NULL));
	rest = ft_strdup(&stash[i]);
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = trim_stash(stash);
	return (line);
}
