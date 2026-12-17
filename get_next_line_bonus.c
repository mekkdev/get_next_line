/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: himekkao <himekkao@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:05:56 by himekkao          #+#    #+#             */
/*   Updated: 2026/12/13 16:40:14 by himekkao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	check_newline(char *stash)
{
	size_t	i;

	if (!stash)
		return (0);
	i = 0;
	while (stash[i])
	{
		if (stash[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

static char	*read_file(int fd, char *stash)
{
	int		char_read;
	char	*buf;
	char	*temp;

	buf = malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (free(stash), (NULL));
	char_read = 1;
	while (!(check_newline (stash)) && char_read > 0)
	{
		char_read = read(fd, buf, BUFFER_SIZE);
		if (char_read < 0)
			return (free(buf), free(stash), (NULL));
		if (char_read == 0)
			break ;
		buf[char_read] = '\0';
		temp = ft_strjoin(stash, buf);
		if (!temp)
			return (free(buf), free(stash), (NULL));
		free(stash);
		stash = temp;
	}
	free(buf);
	return (stash);
}

static char	*update_stash(char *stash)
{
	int		i;
	int		j;
	char	*new_stash;
	int		len_new_stash;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	len_new_stash = ft_strlen(&stash[i]);
	if (len_new_stash == 0)
		return (free(stash), (NULL));
	new_stash = malloc(len_new_stash + 1);
	if (!new_stash)
		return (free(stash), (NULL));
	new_stash[len_new_stash] = '\0';
	j = 0;
	while (stash[i])
		new_stash[j++] = stash[i++];
	free(stash);
	return (new_stash);
}

static char	*extract_line(char *stash)
{
	char	*line;
	int		i;

	i = 0;
	if (stash[i] == '\0')
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	line[i] = '\0';
	while (i > 0 && stash[i - 1])
	{
		i--;
		line[i] = stash[i];
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash[MAX_FD];
	char		*line;

	if (fd < 0 || fd > MAX_FD - 1 || BUFFER_SIZE < 1)
		return (NULL);
	stash[fd] = read_file(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = update_stash(stash[fd]);
	return (line);
}
