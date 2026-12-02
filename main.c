/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: casanch2 <casanch2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 13:37:07 by casanch2          #+#    #+#             */
/*   Updated: 2026/12/01 13:47:41 by casanch2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
//cc -g3 main.c get_next_line_utils.c get_next_line.c && valgrind --leak-check=full --show-leak-kinds=all ./a.out
int main(void)
{
	int fd = open("ex.txt", O_RDONLY);
	char *a;
	int i = 0;
	while ((a = get_next_line(fd)) != NULL)
	{	
		printf("Linea %d: %s", i, a);
		i++;
		free(a);
	}
	close(fd);
	return (0);
}
