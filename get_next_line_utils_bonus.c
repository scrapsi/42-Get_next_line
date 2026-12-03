/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:33:27 by baantoin          #+#    #+#             */
/*   Updated: 2026/12/03 11:33:51 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	gnl_strchr(char *temp)
{
	int	i;

	i = 0;
	if (!temp)
		return (1);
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
	while (temp && temp[l_temp])
		l_temp++;
	while (buffer && buffer[l_buffer])
		l_buffer++;
	strjoined = malloc(sizeof(char) * (l_temp + l_buffer + 1));
	if (strjoined == NULL)
		return (NULL);
	while (temp && temp[++i])
		strjoined[i] = temp[i];
	while (buffer && buffer[++j])
		strjoined[l_temp + j] = buffer[j];
	strjoined[l_temp + l_buffer] = '\0';
	return (strjoined);
}
