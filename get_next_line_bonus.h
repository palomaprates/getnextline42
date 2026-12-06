/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: palomaprates <palomaprates@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 21:30:57 by pprates           #+#    #+#             */
/*   Updated: 2026/12/06 21:43:10 by palomaprate      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
// #  define BUFFER_SIZE 42
# endif
# define FD_MAX 10240
# include <stdlib.h>
# include <unistd.h>

size_t	ft_strlen(const char *s);
void	trim_buffer(char *s);
ssize_t	has_newline(char *s);
char	*ft_strjoin(char *s1, char *s2);
char	*get_next_line(int fd);

#endif
