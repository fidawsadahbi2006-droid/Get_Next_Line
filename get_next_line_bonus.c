/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdahbi <fdahbi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 21:32:17 by fdahbi            #+#    #+#             */
/*   Updated: 2026/12/16 12:20:11 by fdahbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_read(char *stash, int fd)
{
	char	*buffer;
	char	*tmp;
	ssize_t	i;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(NULL, stash));
	while (!ft_strchr(stash, '\n'))
	{
		i = read(fd, buffer, BUFFER_SIZE);
		if (i == -1)
			return (ft_free(buffer, stash));
		if (i == 0)
			break ;
		buffer[i] = '\0';
		tmp = ft_strjoin(stash, buffer);
		free(stash);
		stash = tmp;
		if (!stash)
			return (ft_free(buffer, NULL));
	}
	free(buffer);
	return (stash);
}

static char	*extract_line(char *stash)
{
	size_t	i;
	size_t	j;
	char	*line;

	i = 0;
	j = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*update_stash(char *stash, size_t i, size_t j)
{
	char	*new;
	size_t	left;

	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	left = ft_strlen(stash + i);
	if (left == 0)
		return (ft_free(stash, NULL));
	new = malloc(left + 1);
	if (!new)
		return (ft_free(stash, NULL));
	while (stash[i])
	{
		new[j] = stash[i];
		j++;
		i++;
	}
	new[j] = '\0';
	free (stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash[1048576];
	char		*line;

	if (fd < 0 || fd > 1048575 || BUFFER_SIZE <= 0)
		return (ft_free(NULL, stash[fd]));
	stash[fd] = ft_read(stash[fd], fd);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
	{
		stash[fd] = ft_free(NULL, stash[fd]);
		return (stash[fd]);
	}
	stash[fd] = update_stash(stash[fd], 0, 0);
	return (line);
}
