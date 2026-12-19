/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdahbi <fdahbi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 08:31:08 by fdahbi            #+#    #+#             */
/*   Updated: 2026/12/16 12:19:34 by fdahbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (ft_free(NULL, stash));
	stash = ft_read(stash, fd);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		stash = ft_free(NULL, stash);
		return (stash);
	}
	stash = update_stash(stash, 0, 0);
	return (line);
}
