/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:10:24 by baantoin          #+#    #+#             */
/*   Updated: 2026/11/30 16:50:29 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*check_temp(char *temp)
{
	
}

char	*get_next_line(int fd)
{
	static char *temp;
	char	*buffer;
	int		bytes;
	int		i;

	buffer = NULL;
	i = 0;
	if (!buffer)
	{
		buffer = malloc(BUFFER_SIZE + 1);
		if (!buffer)
			return (NULL);
		buffer[BUFFER_SIZE + 1] = '\0';
	}
	temp = NULL;
	while (!ft_strchr(buffer, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		temp = ft_strjoin(temp, buffer);
		check_temp(temp);
		printf("%s\n", temp);
	}
	
	return (NULL);
}
int	main(void)
{
	int fd;

	fd = open("test", O_RDONLY);
	get_next_line(fd);
	get_next_line(fd);
	get_next_line(fd);
}