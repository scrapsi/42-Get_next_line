/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:51:01 by baantoin          #+#    #+#             */
/*   Updated: 2026/12/01 16:23:16 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h> //remove
#include <stdio.h> //remove

int	gnl_strchr(char *temp)
{
	int	i;

	i = 0;
	while (temp[i])
	{
		if (temp[i] == '\n')
			return (0);
		i++;
	}
	return (1);
}

char	*gnl_strjoin(char *temp, char const *buffer)
{
	char	*strjoined;
	size_t	i;
	size_t	j;
	size_t	l_temp;
	size_t	l_buffer;

	l_temp = 0;
	l_buffer = 0;
	i = -1;
	j = -1;
	while (temp[l_temp])
		l_temp++;
	while (buffer[l_buffer])
		l_buffer++;
	strjoined = malloc(sizeof(char) * (l_temp + l_buffer + 1));
	if (strjoined == NULL)
		return (NULL);
	while (temp[++i])
		strjoined[i] = temp[i];
	while (buffer[++j])
		strjoined[i + j] = buffer[j];
	strjoined[l_temp + l_buffer] = '\0';
	return (strjoined);
}

char	*gnl_read_buffer(char *buffer, int fd)
{
	static char	*temp;
	char		*line;
	char		*strjoined;
	size_t		bytes;

	bytes = 1;
	while (!temp || !gnl_strchr(temp))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(buffer);
			return (NULL);
		}
		buffer[bytes] = '\0';
		strjoined = gnl_strjoin(temp, buffer);
	}
	free(buffer);
	return (NULL);
}

char	*get_next_line(int fd)
{
	char	*buffer;

	if (!fd || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE);
	if (!buffer)
		return (NULL);
	gnl_read_buffer(buffer, fd);
	return (NULL);
}

/* int	main(void)
{
	char	*res;
	char	*temp;
	char	*buffer;
	int		fd;

	temp = "test";
	buffer = "test";
	res = NULL;
	fd = open("test_edges.txt", O_RDONLY);
	res = gnl_strjoin(temp, buffer);
	printf("final res :%s\n", res);
	return (0);
} */
