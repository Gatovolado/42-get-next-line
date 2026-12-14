/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: casanch2 <casanch2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:09:37 by casanch2          #+#    #+#             */
/*   Updated: 2026/12/14 15:09:37 by casanch2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*text_read(int fd, char *store)
{
	char	buf[BUFFER_SIZE + 1];
	ssize_t	bytes;

	bytes = 1;
	while (!(ft_strchr(store, '\n')) && bytes != 0)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes == -1)
			return (free(store), NULL);
		buf[bytes] = '\0';
		store = ft_strjoin(store, buf);
	}
	return (store);
}

char	*extract_line(char *store)
{
	char	*line;
	int		i;
	int		len;

	i = 0;
	len = 0;
	if (store[0] == '\0')
		return (NULL);
	while (store[len] != '\n' && store[len] != '\0')
		len++;
	if (store[len] == '\n')
		len++;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	while (i < len)
	{
		line[i] = store[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*update_store(char *store)
{
	char	*newstore;
	int		len;
	int		i;

	len = 0;
	i = 0;
	while (store[len] != '\n' && store[len] != '\0')
		len++;
	if (!store[len])
		return (free(store), NULL);
	newstore = malloc(sizeof(char) * (ft_strlen(store) - len + 1));
	if (!newstore)
		return (NULL);
	while (store[len++])
	{
		newstore[i] = store[len];
		i++;
	}
	newstore[i] = '\0';
	return (free(store), newstore);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*store[3000];

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	store[fd] = text_read(fd, store[fd]);
	if (!store[fd])
		return (NULL);
	line = extract_line(store[fd]);
	store[fd] = update_store(store[fd]);
	return (line);
}
