/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:45 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:46 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Copia para *line todo o conteúdo guardado até o primeiro '\n'
** (sem incluir o '\n'), liberando os pedaços já consumidos e
** deslocando o restante da linha seguinte para o início do buffer.
** Retorna 1 se ainda sobrou conteúdo não lido no fd, 0 caso contrário.
*/
static int
	write_next_line(t_str **str, char **line)
{
	int		idx[2];
	int		remaining;
	t_str	*next;

	idx[1] = 0;
	remaining = 0;
	while (*str)
	{
		idx[0] = 0;
		while ((*str)->content[idx[0]] && (*str)->content[idx[0]] != '\n')
			(*line)[idx[1]++] = (*str)->content[idx[0]++];
		if ((*str)->content[idx[0]++] == '\n' && (remaining = 1))
		{
			idx[1] = 0;
			while ((*str)->content[idx[0]])
				(*str)->content[idx[1]++] = (*str)->content[idx[0]++];
			(*str)->content[idx[1]] = 0;
			break ;
		}
		next = (*str)->next;
		free((*str)->content);
		free(*str);
		*str = next;
	}
	return (remaining);
}

/*
** Libera a lista de descritores 'list'. Se 'fd' for negativo, libera tudo
** (erro fatal); senão libera só o nó daquele fd específico (fim de arquivo
** normal). 'buf' é um buffer solto extra para liberar junto, se houver.
*/
static int
	free_all(t_fd **list, int fd, char *buf)
{
	t_fd	*first;
	t_fd	*lt[2];

	first = (list) ? *list : NULL;
	lt[0] = NULL;
	while (list && *list)
	{
		lt[1] = (*list)->next;
		if (fd < 0 || (*list)->fd == fd)
		{
			if (first == (*list))
				first = lt[1];
			str_clear(&(*list)->str);
			free((*list));
			if (lt[0])
				lt[0]->next = lt[1];
		}
		lt[0] = (*list);
		(*list) = lt[1];
	}
	if (list)
		*list = first;
	if (buf)
		free(buf);
	return (0);
}

/*
** Função pública do get_next_line: devolve, uma chamada por vez, a
** próxima linha de 'fd' (sem o '\n'). Devolve 1 enquanto houver linha,
** 0 no fim do arquivo (ou erro). *line é alocado internamente; quem
** chama deve dar free() depois de usar. 'list' é static para lembrar
** o estado de cada fd entre uma chamada e a próxima.
*/
int
	get_next_line(int fd, char **line)
{
	static t_fd	*list = NULL;
	t_fd		*current;
	int			read_rem;
	char		*buffer;
	int			r;

	current = find_fd(&list, fd, &read_rem);
	if (!current)
		return (free_all(&list, -1, NULL) | -1);
	if ((buffer = NULL) || (!read_rem && current->str))
		read_rem = !find_nl(current->str, NULL);
	if (read_rem && (r = read_file_until_nl(&current->str, fd)) < 0)
		return (free_all(&list, (r == -1) ? -1 : fd, NULL) | -1);
	if (!malloc_next_line(&current->str, line))
		return (free_all(&list, -1, NULL) | -1);
	if (!(read_rem = write_next_line(&current->str, line)))
	{
		buffer = (char *)malloc(sizeof(*buffer) * (BUFFER_SIZE + 1));
		if (!buffer)
			return (free_all(&list, -1, NULL));
		r = read_file(&current->str, buffer, fd);
		if (free_all(NULL, -1, buffer) || r < 0)
			return (free_all(&list, fd, NULL) | -1);
	}
	if (r > 0 || read_rem)
		return (1);
	return (free_all(&list, fd, NULL));
}
