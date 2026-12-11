#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int main(int ac, char**av)
{
	if (ac == 2)
	{
		int fd = open(av[1], 0b0);
		char *line;
		int i = 1;
		while ((line = get_next_line(fd)) != NULL)
		{	
			printf("Linea %d: %s", i, line);
			i++;
			free(line);
		}
		close(fd);
	}
	return (0);
}

// int main(int ac, char**av)
// {
// 	if (ac == 2) {
// 		int fd = open(av[1], 0b0);
// 		char *line = get_next_line(fd);
// 		printf("STORE:%s", line);
// 	}
// 	return 0;
// }