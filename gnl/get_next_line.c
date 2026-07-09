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
	t_str	*next;

	idx[1] = 0;
	while (*str)
	{
		idx[0] = 0;
		while ((*str)->content[idx[0]] && (*str)->content[idx[0]] != '\n')
			(*line)[idx[1]++] = (*str)->content[idx[0]++];
		if ((*str)->content[idx[0]] == '\n')
			break ;
		next = (*str)->next;
		free((*str)->content);
		free(*str);
		*str = next;
	}
	if (!*str)
		return (0);
	idx[0]++;
	idx[1] = 0;
	while ((*str)->content[idx[0]])
		(*str)->content[idx[1]++] = (*str)->content[idx[0]++];
	(*str)->content[idx[1]] = 0;
	return (1);
}

/*
** Remove o nó 'node' da lista (religando 'prev' em 'next', se houver
** um nó anterior) e libera sua memória. Usada só por free_all().
*/
static void
	remove_fd(t_fd *node, t_fd *prev, t_fd *next)
{
	str_clear(&node->str);
	free(node);
	if (prev)
		prev->next = next;
}

/*
** Libera a lista de descritores 'list'. Se 'fd' for negativo, libera tudo
** (erro fatal); senão libera só o nó daquele fd específico (fim de arquivo
** normal). 'buf' é um buffer solto extra para liberar junto, se houver.
*/
int
	free_all(t_fd **list, int fd, char *buf)
{
	t_fd	*first;
	t_fd	*prev;
	t_fd	*next;

	if (buf)
		free(buf);
	if (!list)
		return (0);
	first = *list;
	prev = NULL;
	while (*list)
	{
		next = (*list)->next;
		if (fd < 0 || (*list)->fd == fd)
		{
			if (first == *list)
				first = next;
			remove_fd(*list, prev, next);
		}
		else
			prev = *list;
		*list = next;
	}
	*list = first;
	return (0);
}

/*
** Acha (ou cria) o nó do fd, garante que exista pelo menos uma linha
** completa guardada (lendo mais do arquivo se preciso), e devolve o
** resultado dessa leitura (0/1), ou um valor negativo (já com toda a
** limpeza feita) se algo tiver falhado.
*/
static int
	start_read(t_fd **list, int fd, t_fd **current, int *read_rem)
{
	int	r;

	*current = find_fd(list, fd, read_rem);
	if (!*current)
		return (free_all(list, -1, NULL) | -1);
	if (!*read_rem && (*current)->str)
		*read_rem = !find_nl((*current)->str, NULL);
	r = 0;
	if (*read_rem)
		r = read_file_until_nl(&(*current)->str, fd);
	if (r < 0)
	{
		if (r == -1)
			return (free_all(list, -1, NULL) | -1);
		return (free_all(list, fd, NULL) | -1);
	}
	return (r);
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
	int			r;

	r = start_read(&list, fd, &current, &read_rem);
	if (r < 0)
		return (r);
	if (!malloc_next_line(&current->str, line))
		return (free_all(&list, -1, NULL) | -1);
	read_rem = write_next_line(&current->str, line);
	if (!read_rem)
	{
		r = read_ahead(&current->str, fd, &list);
		if (r < 0)
			return (r);
	}
	if (r > 0 || read_rem)
		return (1);
	return (free_all(&list, fd, NULL));
}
