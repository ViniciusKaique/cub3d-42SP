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

static void
	remove_fd(t_fd *node, t_fd *prev, t_fd *next)
{
	str_clear(&node->str);
	free(node);
	if (prev)
		prev->next = next;
}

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
