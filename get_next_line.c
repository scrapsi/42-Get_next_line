/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:10:24 by baantoin          #+#    #+#             */
/*   Updated: 2026/12/01 11:26:44 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *temp)
{
	int	i;

	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (temp[i] == '\n')
		i++;
	return (ft_substr(temp, 0, i));
}

char	*trim_temp(char *temp, int bytes_read)
{
	int	i;

	i = 0;
	if (bytes_read == 0)
		return (temp);
	while (temp[i] != '\n')
		i++;
	i++;
	return (temp + i);
}
char	*get_next_line(int fd)
{
	static char	*temp;
	char		*buffer;
	char		*line;
	int			bytes_read;
	int			i;

	i = 0;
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
		{
			free(buffer);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(temp, buffer);
	}
	free(buffer);
	if (bytes_read == 0)
	{
		if (!temp)
			return (NULL);
		line = extract_line(temp);
		free(temp);
		temp = NULL;
		return (line);
	}
	line = extract_line(temp);
	temp = trim_temp(temp, bytes_read);
	return (line);
}

int	main(void)
{
	int fd;

	fd = open("test", O_RDONLY);

	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));

	// get_next_line(fd);
	// get_next_line(fd);
}