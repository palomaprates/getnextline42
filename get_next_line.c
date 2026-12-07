/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprates <pprates@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:19:29 by pprates           #+#    #+#             */
/*   Updated: 2026/12/07 16:58:35 by pprates          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1];
	ssize_t		read_bytes;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	line = NULL;
	if (*buffer)
		line = ft_strjoin(line, buffer);
	while (!has_newline(line))
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			buffer[0] = '\0';
			free(line);
			return (NULL);
		}
		buffer[read_bytes] = '\0';
		if (read_bytes == 0)
			break ;
		line = ft_strjoin(line, buffer);
		if (!line)
			return (NULL);
	}
	trim_buffer(buffer);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>
// int	main()
// {
// 	int fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 		return (1);
// 		char *res = get_next_line(fd);
// 		printf("%s\n", res);
// 		free(res);
// }
