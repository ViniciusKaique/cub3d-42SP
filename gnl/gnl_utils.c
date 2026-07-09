/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:48 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:49 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Acha (ou cria) na lista 'list' o nó correspondente ao descritor 'fd'.
** *new é preenchido com 1 se o nó teve que ser criado agora (primeira
** vez que lemos esse fd), ou 0 se ele já existia.
*/
t_fd
	*find_fd(t_fd **list, int fd, int *new)
{
	t_fd	*ret;
	t_fd	*first;

	ret = NULL;
	first = *list;
	*new = 0;
	while (*list && !ret)
	{
		if ((*list)->fd == fd)
			ret = *list;
		*list = (*list)->next;
	}
	*list = first;
	if (!ret)
	{
		ret = (t_fd *)malloc(sizeof(*ret));
		if (!ret)
			return (NULL);
		ret->fd = fd;
		ret->next = *list;
		ret->str = NULL;
		*list = ret;
		*new = 1;
	}
	return (ret);
}

/*
** Procura um '\n' dentro do que já temos guardado. Duas formas de uso:
** - find_nl(lista_de_pedacos, NULL): procura nos pedaços já lidos do fd;
** - find_nl(NULL, buffer): procura só dentro de um buffer recém-lido.
** Retorna 1 se encontrou, 0 caso contrário.
*/
int
	find_nl(t_str *str, char *sim_str)
{
	int	i;

	if (!str)
	{
		i = 0;
		while (sim_str[i] && sim_str[i] != '\n')
			i++;
		if (sim_str[i] == '\n')
			return (1);
	}
	else
	{
		while (str)
		{
			i = 0;
			while (str->content[i] && str->content[i] != '\n')
				i++;
			if (str->content[i] == '\n')
				return (1);
			str = str->next;
		}
	}
	return (0);
}

/*
** Lê até BUFFER_SIZE bytes de 'fd' e, se algo foi lido, guarda uma cópia
** no final da lista 'str' (um novo pedaço por leitura, via str_add_back).
** Retorna: 1 se leu algo, 0 se chegou ao fim do arquivo, -1 se read()
** falhou, ou -2 se a alocação de memória falhou.
*/
int
	read_file(t_str **str, char *buffer, int fd)
{
	int		r;
	char	*content;

	r = read(fd, buffer, BUFFER_SIZE);
	if (r <= 0)
	{
		if (r < 0)
			return (-1);
		return (0);
	}
	buffer[r] = 0;
	content = ft_strdup(buffer);
	if (!str_add_back(str, content))
		return (-2);
	return (1);
}

/*
** Continua lendo pedaços de 'fd' até encontrar um '\n' (ou até acabar
** o arquivo). Retorna 1 em sucesso, -2 se read_file() reportar erro de
** leitura/alocação.
*/
int
	read_file_until_nl(t_str **str, int fd)
{
	char	*buffer;
	int		r;

	buffer = (char *)malloc(sizeof(*buffer) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (-1);
	r = read_file(str, buffer, fd);
	while (r > 0)
	{
		if (find_nl(NULL, buffer))
			break ;
		r = read_file(str, buffer, fd);
	}
	free(buffer);
	if (r < 0)
		return (-2);
	return (1);
}

/*
** Calcula o tamanho da próxima linha (até o '\n' ou fim dos dados
** guardados) e aloca *line com esse tamanho + 1 (para o '\0' final).
** O conteúdo em si é preenchido depois por write_next_line().
*/
int
	malloc_next_line(t_str **str, char **line)
{
	t_str	*first;
	int		i;
	int		j;
	char	*buffer;

	first = *str;
	j = 0;
	while (*str)
	{
		i = 0;
		while ((*str)->content[i] && (*str)->content[i] != '\n' && ++j)
			i++;
		if ((*str)->content[i] == '\n')
			break ;
		*str = (*str)->next;
	}
	*str = first;
	buffer = (char *)malloc(sizeof(*buffer) * (j + 1));
	if (!buffer)
		return (0);
	*line = buffer;
	(*line)[j] = 0;
	return (1);
}
