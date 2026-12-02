/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: casanch2 <casanch2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 12:55:54 by casanch2          #+#    #+#             */
/*   Updated: 2026/12/01 17:30:18 by casanch2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*temp_read(int fd)
{
	char	*buf;
	char	*temp;
	int		n_read;

	temp = ft_calloc(1);
	buf = ft_calloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	n_read = 1;
	while (n_read > 0 && temp && !ft_strchr(temp, '\n'))
	{
		n_read = read(fd, buf, BUFFER_SIZE);
		if (n_read == -1)
			return (free(buf), free(temp), NULL);
		buf[n_read] = '\0';
		temp = ft_strjoin(temp, buf);
	}
	return (free(buf), temp);
}
char	*aux_funtion(char *temp, char **recyclebin)
{
	char	*aux;

	aux = temp;
	temp = ft_strjoin(*recyclebin, aux);
	free(aux);
	if (ft_strchr(temp, '\n'))
		*recyclebin = ft_strdup(ft_strchr(temp, '\n') + 1);
	if (ft_strchr(temp, '\n'))
		return (*(ft_strchr(temp, '\n') + 1) = '\0', temp);
	if (!*temp)
		temp = *recyclebin;
	return (*recyclebin = NULL, temp);
}
char	*get_line(int fd, char **recyclebin)
{
	char	*temp;

	temp = temp_read(fd);
	if (!*temp && !*recyclebin)
		return (free(temp), NULL);
	if (!*recyclebin)
	{
		*recyclebin = ft_calloc((ft_strlen(ft_strchr(temp, '\n'))) + 1);
		recyclebin[ft_strlen(ft_strchr(temp, '\n')) + 1] = '\0';
		if (!*recyclebin)
			return (free(temp), NULL);
	}
	if (ft_strchr(*recyclebin, '\n') != NULL)
	{
		*recyclebin = ft_strjoin(*recyclebin, temp);
		free(temp);
		temp = *recyclebin;
		*recyclebin = ft_strdup(ft_strchr(temp, '\n') + 1);
		return (*(ft_strchr(temp, '\n') + 1) = '\0', temp);
	}
	// temp = ft_strjoin(*recyclebin, temp);
	// if (ft_strchr(temp, '\n'))
	// 	*recyclebin = ft_strjoin(*recyclebin, ft_strchr(temp, '\n') + 1);
	// if (ft_strchr(temp, '\n'))
	// 	return (*(ft_strchr(temp, '\n') + 1) = '\0', temp);
	// if (!*temp)
	// 	temp = *recyclebin;
	// return (*recyclebin = NULL, temp);
	return(aux_funtion(temp, recyclebin));
}

char	*get_next_line(int fd)
{
	static char	*recyclebin;
	char		*str;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	str = get_line(fd, &recyclebin);
	return (str);
}
