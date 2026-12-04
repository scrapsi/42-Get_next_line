/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baantoin <baantoin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:33:25 by baantoin          #+#    #+#             */
/*   Updated: 2026/12/04 08:28:41 by baantoin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# ifndef FD_MAX
#  define FD_MAX 1024
# endif

# include <stdlib.h>
# include <unistd.h>

char	*get_next_line(int fd);
char	*gnl_read_buffer(char *temp, char *buffer, int fd);
char	*gnl_strjoin(char *temp, char const *buffer);
char	*gnl_get_line(char *temp);
char	*gnl_get_rest(char *temp);
char	*gnl_free(char *temp);
int		gnl_has_newline(char *temp);

#endif