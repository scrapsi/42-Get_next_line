/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:10:24 by baantoin          #+#    #+#             */
/*   Updated: 2026/12/01 13:35:10 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *temp)
{
	size_t	i;

	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (temp[i] == '\n')
		i++;
	return (ft_substr(temp, 0, i));
}

static char	*trim_temp(char *temp)
{
	size_t	i;
	char	*rest;

	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (!temp[i])
	{
		free(temp);
		return (NULL);
	}
	rest = ft_strdup(temp + i + 1);
	free(temp);
	return (rest);
}

char	*free_error(char *buffer, char *temp)
{
	free(buffer);
	free(temp);
	temp = NULL;
	return (NULL);
}

char	*verif_bytes(size_t bytes_read, char **temp)
{
	char	*line;

	if (bytes_read == 0)
	{
		if (!*temp)
			return (NULL);
		line = extract_line(*temp);
		free(*temp);
		*temp = NULL;
		return (line);
	}
	if (!*temp)
		return (NULL);
	line = extract_line(*temp);
	*temp = trim_temp(*temp);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*temp;
	char		*temp_joined;
	char		*buffer;
	size_t		bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0 && (!temp || !ft_strchr(temp, '\n')))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free_error(buffer, temp));
		buffer[bytes_read] = '\0';
		temp_joined = ft_strjoin(temp, buffer);
		if (!temp_joined)
			return (free_error(buffer, temp));
		free(temp);
		temp = temp_joined;
	}
	free(buffer);
	return (verif_bytes(bytes_read, &temp));
}

int	main(void)
{
	int fd;
	char *line;
	fd = open("test", O_RDONLY);
	line = get_next_line(fd);
	printf("%s", line);
	free(line);
} 