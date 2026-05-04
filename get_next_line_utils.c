/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajlidi <ajlidi@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 07:57:49 by ajlidi            #+#    #+#             */
/*   Updated: 2026/05/04 08:18:08 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_memmove(char *dest, const char *src, int n)
{
	int	i;

	i = 0;
	if (dest < src)
	{
		while (i < n)
		{
			dest[i] = src[i];
			i++;
		}
	}
	else if (dest > src)
	{
		while (n > 0)
		{
			dest[n - 1] = src[n - 1];
			n--;
		}
	}
	return (dest);
}

int	find_retour(char *buf, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		if (buf[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

static int	copy(char *dest, char *buffer, int comm, int len)
{
	int	j;

	j = 0;
	while (j < len)
	{
		dest[comm] = buffer[j];
		comm++;
		j++;
	}
	return (comm);
}

char	*ft_strjoin(char *buffer, int len, char *src, int trv)
{
	int		i;
	char	*dest;

	i = 0;
	while (src && src[i] != '\0')
		i ++;
	if (trv)
		len += 1;
	dest = malloc((i + len + 1) * sizeof(char));
	if (dest == NULL)
		return (NULL);
	i = 0;
	while (src && src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	i = copy(dest, buffer, i, len);
	if (src)
		free(src);
	dest[i] = '\0';
	return (dest);
}
