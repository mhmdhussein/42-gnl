/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohhusse <mohhusse@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/26 15:28:07 by mohhusse          #+#    #+#             */
/*   Updated: 2024/06/26 15:37:12 by mohhusse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_strchr(const char *s, int c)
{
	char	ch;

	ch = (char)c;
	while (*s)
	{
		if (*s == ch)
			return ((char *)s);
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (NULL);
}

static char	*set_line(char *line)
{
	char	*stored;
	ssize_t	i;

	i = 0;
	if (!line)
		return (NULL);
	while (line[i] && line[i] != '\n')
		i++;
	if (!line[i] || !line[i + 1])
		return (NULL);
	stored = ft_substr(line, i + 1, ft_strlen(line) - i - 1);
	if (!stored || !*stored)
	{
		free(stored);
		return (NULL);
	}
	line[i + 1] = '\0';
	return (stored);
}

static char	*fill_line(int fd, char *stored, char *buffer)
{
	char		*tmp;
	ssize_t		bytes_read;

	bytes_read = 1;
	if (stored && ft_strchr(stored, '\n'))
		return (stored);
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(stored), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		if (!stored)
			stored = ft_strdup("");
		tmp = stored;
		stored = ft_strjoin(tmp, buffer);
		free(tmp);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (stored);
}

char	*get_next_line(int fd)
{
	static char	*stored[FD_MAX];
	char		*line;
	char		*buffer;

	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
	{
		free(stored[fd]);
		free(buffer);
		stored[fd] = NULL;
		buffer = NULL;
		return (NULL);
	}
	if (!buffer)
		return (NULL);
	if (!stored[fd] || !ft_strchr(stored[fd], '\n'))
		stored[fd] = fill_line(fd, stored[fd], buffer);
	line = stored[fd];
	free(buffer);
	buffer = NULL;
	if (!line)
		return (NULL);
	stored[fd] = set_line(line);
	return (line);
}
