/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl_eof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 16:30:00 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 16:30:00 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int
	read_ahead(t_str **str, int fd, t_fd **list)
{
	char	*buffer;
	int		r;

	buffer = (char *)malloc(sizeof(*buffer) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (free_all(list, -1, NULL));
	r = read_file(str, buffer, fd);
	free_all(NULL, -1, buffer);
	if (r < 0)
		return (free_all(list, fd, NULL) | -1);
	return (r);
}
