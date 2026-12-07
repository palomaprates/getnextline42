/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprates <pprates@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 21:30:57 by pprates           #+#    #+#             */
/*   Updated: 2026/12/06 21:30:57 by pprates          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	buffer[FOPEN_MAX][BUFFER_SIZE + 1];
	ssize_t		read_bytes;
	char		*line;

	if (fd < 0 || fd >= FOPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	if (*buffer[fd])
		line = ft_strjoin(line, buffer[fd]);
	while (!has_newline(line))
	{
		read_bytes = read(fd, buffer[fd], BUFFER_SIZE);
		if (read_bytes == -1)
		{
			buffer[fd][0] = '\0';
			free(line);
			return (NULL);
		}
		buffer[fd][read_bytes] = '\0';
		if (read_bytes == 0)
			break ;
		line = ft_strjoin(line, buffer[fd]);
	}
	trim_buffer(buffer[fd]);
	return (line);
}
