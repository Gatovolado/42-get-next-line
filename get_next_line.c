#include "get_next_line.h"

/*
	Objetivo: devolver el troncho
	1. bucle: comprueba si hay \n en el troncho
	1.1 hacer una lectura y guardarlo en el bloquecito
	1.2 apendizar lo leido al troncho sin leakear
*/
#include <stdio.h>
char *text_read(int fd, char *store)
{
	char buf[BUFFER_SIZE + 1];
	//char *aux;
	ssize_t bytes;

	while (!(ft_strchr(store, '\n')) && bytes != 0) 
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes == -1)
			return (free(store), NULL); // hay que hacer free seguro
		buf[bytes] = '\0';
		//aux = store;
		store = ft_strjoin(store, buf);
		//free(aux);
	}
	return (store);
}
/*
	Objetvito: devolver la linea con el salto de linea si tiene
	1. encontrar el salto de linea en store
	2. copiar en line el contenido de store hasta el \n si tiene
*/
char *extract_line(char *store)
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
/*
	Objetivo: devolver el store con el contenido despues del primer \n
	1. guardar la direccion del puntero para liberarlo
	2. apuntar con store a despues del \n
*/
char *update_store(char *store)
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

/*
	Objetivo: Devolver la siguente linea en fd
	1. leer en bucle hasta encontrar una ocurrencia de \n
	2. dividir el troncho:
	2.1 linea debe ser  desde el principio hasta la primera ocurrencia de \n
	2.2 el static tiene que ser lo demas
*/
char *get_next_line(int fd)
{
	char *line = NULL;
	static char *store;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	store = text_read(fd, store);
	if (!store)
		return (NULL);
	//line = store; // provisional andamios ---> scafolding
	line = extract_line(store);
	store = update_store(store);
	//line = store; // provisional andamios ---> scafolding
	return (line);
}