/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajlidi <ajlidi@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 08:16:57 by ajlidi            #+#    #+#             */
/*   Updated: 2026/05/04 10:07:07 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdint.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <string.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 100
# endif

typedef struct s_buffer
{
	char	buffer[BUFFER_SIZE];
	int		fd;
}	t_buffer;

char	*get_next_line(int fd);
char	*ft_memmove(char *dest, const char *src, int n);
int		find_retour(char *buf, int len);
char	*ft_strjoin(char *buffer, int len, char *src, int trv);

#endif
