/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:33:23 by baantoin          #+#    #+#             */
/*   Updated: 2026/12/04 08:28:41 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*gnl_read_buffer(char *temp, char *buffer, int fd)
{
	char	*joined;
	ssize_t	bytes;

	bytes = 1;
	while (bytes > 0 && !gnl_has_newline(temp))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(temp);
			return (NULL);
		}
		buffer[bytes] = '\0';
		joined = gnl_strjoin(temp, buffer);
		free(temp);
		temp = joined;
		if (!temp)
			return (NULL);
	}
	return (temp);
}

char	*gnl_free(char *temp)
{
	free(temp);
	temp = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*temp[FD_MAX];
	char		*buffer;
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		temp[fd] = gnl_free(temp[fd]);
		return (NULL);
	}
	temp[fd] = gnl_read_buffer(temp[fd], buffer, fd);
	free(buffer);
	line = NULL;
	if (temp[fd] && temp[fd][0])
		line = gnl_get_line(temp[fd]);
	if (!line)
	{
		temp[fd] = gnl_free(temp[fd]);
		return (NULL);
	}
	temp[fd] = gnl_get_rest(temp[fd]);
	return (line);
}

char	*gnl_get_line(char *temp)
{
	char	*line;
	size_t	len;
	size_t	i;

	len = 0;
	while (temp[len] && temp[len] != '\n')
		len++;
	if (temp[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = temp[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*gnl_get_rest(char *temp)
{
	char	*rest;
	size_t	start;

	start = 0;
	while (temp[start] && temp[start] != '\n')
		start++;
	if (!temp[start] || !temp[start + 1])
	{
		free(temp);
		return (NULL);
	}
	rest = gnl_strjoin(NULL, temp + start + 1);
	free(temp);
	return (rest);
}
