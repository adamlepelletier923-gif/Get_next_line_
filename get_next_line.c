/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajlidi <ajlidi@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 08:07:09 by ajlidi            #+#    #+#             */
/*   Updated: 2026/05/04 10:06:46 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	read_buffer(t_buffer *data, int *start, char **dest, int *end)
{
	int	jug;
	int	iota;

	jug = read(data->fd, data->buffer + *start, BUFFER_SIZE - *start);
	*end = *start + jug;
	if (jug < 0)
		return (-2);
	if (jug == 0 && *start == 0)
		return (-1);
	iota = find_retour(data->buffer, *end);
	if (iota >= 0)
	{
		*dest = ft_strjoin(data->buffer, iota, *dest, 1);
		*start = iota + 1;
		return (1);
	}
	*start = 0;
	*dest = ft_strjoin(data->buffer, *end, *dest, 0);
	return (0);
}

char	*read_line(t_buffer *data, int *start)
{
	char	*dest;
	int		jug;
	int		end;

	dest = NULL;
	jug = read_buffer(data, start, &dest, &end);
	if (jug == -2)
		return (NULL);
	while (jug == 0)
	{
		jug = read_buffer(data, start, &dest, &end);
		if (jug == -1)
			return (dest);
		if (jug == -2)
			return (NULL);
	}
	if (jug == 1)
	{
		ft_memmove(data->buffer, data->buffer + *start, end - *start);
		*start = end - *start;
	}
	return (dest);
}

char	*get_next_line(int fd)
{
	static int		size;
	static t_buffer	data;

	data.fd = fd;
	if (data.fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	return (read_line(&data, &size));
}
/*
int main(void)
{
    int fd = open("test.txt", O_RDONLY);
    char *buf;

    if (fd < 0)
        return (1);
    buf = get_next_line(fd);
	if (buf == NULL)
		printf("Erreur");
	while (buf != NULL)
    {
        printf("%s", buf);
        free(buf);
        buf = get_next_line(fd);
    }
    close(fd);
    return (0);
}*/
