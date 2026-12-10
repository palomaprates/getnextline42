/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprates <pprates@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:33:59 by pprates           #+#    #+#             */
/*   Updated: 2026/12/06 21:28:00 by pprates      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# include <stdlib.h>
# include <unistd.h>

size_t	ft_strlen(const char *s);
void	trim_buffer(char *s);
ssize_t	has_newline(char *s);
char	*ft_strjoin(char *s1, char *s2);
size_t	line_len(char *s);
char	*get_next_line(int fd);

#endif
